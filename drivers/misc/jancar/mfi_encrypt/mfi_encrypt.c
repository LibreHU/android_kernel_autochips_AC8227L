// SPDX-License-Identifier: GPL-2.0
/*
 * Jancar "mfi_encrypt" driver of the stock AC8227L kernel (drivers/misc/jancar/mfi_encrypt/mfi_encrypt.c of the
 * Jancar V1.1.80R6 kernel). Jancar did not publish the source: this file is rebuilt from the stock kernel
 * binary (debug information, symbols and disassembly), with the same names, I2C transfers, key and result.
 *
 * Despite the name, this is not the Apple MFi coprocessor: it is a Jancar anti-copy check with an I2C chip
 * ("jancar,mfi_encrypt" at 0x62 in the stock ODMDTBO). A read of /proc/mfi_encrypt:
 *   1. writes register 0xA0 with 8 random bytes (each a random u32 % 255),
 *   2. waits 50 ms, reads 10 bytes from register 0xA0,
 *   3. turns the answer back into 8 bytes with EDesEn_Crypt() and the 16-byte key below,
 *   4. gives "1\n" if they match the random bytes, "0\n" otherwise.
 * Writes are accepted and ignored. No app, library or binary of a JCAC10003 V1.1.21R7 unit reads the file.
 *
 * Differences with the stock driver: the read returns the length of the text (the stock one returned the
 * requested size, so a reader got bytes past "1\n") and never copies more than the reader asked for.
 */

#include <linux/delay.h>
#include <linux/i2c.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/proc_fs.h>
#include <linux/random.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/uaccess.h>

#define MFI_PROC_NAME		"mfi_encrypt"
#define MFI_REG			0xA0
#define MFI_CHALLENGE_LEN	8
#define MFI_ANSWER_LEN		10

struct mfi_encrypt_data {
	struct device *dev;
	struct i2c_client *client;
};

static struct mfi_encrypt_data *mfi_encrypt;
static struct proc_dir_entry *mfi_debug_proc_entry;

/* key of the stock kernel (EDesEn_Crypt(), mfi_encrypt.c lines 71-86) */
static const u8 mfi_key[16] = {
	0x9F, 0x2E, 0xD2, 0x8B, 0xA9, 0x2D, 0xB4, 0x8F,
	0xA4, 0x30, 0xC4, 0x5F, 0xA3, 0xC4, 0x9D, 0x8F,
};

/* bit order of a byte reversed */
static u8 Encry(u8 b)
{
	b = (b >> 4) | (b << 4);
	b = ((b << 2) & 0xCC) | ((b >> 2) & 0x33);
	b = ((b << 1) & 0xAA) | ((b >> 1) & 0x55);
	return b;
}

/* 10 answer bytes -> 8 bytes to compare with the challenge */
static void EDesEn_Crypt(const u8 *answer, u8 *out)
{
	u8 t[MFI_CHALLENGE_LEN];
	u8 tmp;
	int i;

	for (i = 0; i < MFI_CHALLENGE_LEN; i++)
		t[i] = (u8)((answer[i] << i) | (answer[i + 1] >> (8 - i)));

	for (i = 0; i < MFI_CHALLENGE_LEN / 2; i++) {
		tmp = t[i];
		t[i] = t[MFI_CHALLENGE_LEN - 1 - i];
		t[MFI_CHALLENGE_LEN - 1 - i] = tmp;
	}

	for (i = 0; i < MFI_CHALLENGE_LEN; i++)
		t[i] = Encry(t[i]);

	for (i = 0; i < MFI_CHALLENGE_LEN; i++)
		out[i] = t[i] ^ answer[9] ^ mfi_key[i] ^ mfi_key[i + 8];
}

/* register 0xA0 + 8 bytes, one message (the transfer result is not checked, as in the stock driver) */
static int mfi_i2c_write(const u8 *data)
{
	struct i2c_client *client = mfi_encrypt->client;
	u8 buf[1 + MFI_CHALLENGE_LEN];
	struct i2c_msg msg = {
		.addr = client->addr,
		.flags = 0,
		.len = sizeof(buf),
		.buf = buf,
	};

	buf[0] = MFI_REG;
	memcpy(&buf[1], data, MFI_CHALLENGE_LEN);
	return i2c_transfer(client->adapter, &msg, 1);
}

/* register 0xA0, then 10 bytes */
static int mfi_i2c_read(u8 *data)
{
	struct i2c_client *client = mfi_encrypt->client;
	u8 reg = MFI_REG;
	struct i2c_msg msgs[2] = {
		{
			.addr = client->addr,
			.flags = 0,
			.len = 1,
			.buf = &reg,
		}, {
			.addr = client->addr,
			.flags = I2C_M_RD,
			.len = MFI_ANSWER_LEN,
			.buf = data,
		},
	};

	return i2c_transfer(client->adapter, msgs, 2);
}

static ssize_t mfi_debug_read_proc(struct file *file, char __user *ubuf, size_t count, loff_t *ppos)
{
	u8 challenge[MFI_CHALLENGE_LEN] = { 0 };
	u8 answer[MFI_ANSWER_LEN] = { 0 };
	u8 calc[MFI_CHALLENGE_LEN] = { 0 };
	char text[4];
	int pass = 1;
	u32 rnd;
	int len;
	int i;

	if (*ppos)
		return 0;
	if (!mfi_encrypt)
		return -ENODEV;

	for (i = 0; i < MFI_CHALLENGE_LEN; i++) {
		get_random_bytes(&rnd, sizeof(rnd));
		challenge[i] = rnd % 255;
	}

	mfi_i2c_write(challenge);
	msleep(50);
	mfi_i2c_read(answer);
	EDesEn_Crypt(answer, calc);

	for (i = 0; i < MFI_CHALLENGE_LEN; i++)
		if (challenge[i] != calc[i])
			pass = 0;

	if (pass)
		pr_err("EDesEn_Crypt pass!!!\r\n");
	else
		pr_err("EDesEn_Crypt failed!!!\r\n");

	len = scnprintf(text, sizeof(text), "%d\n", pass);
	return simple_read_from_buffer(ubuf, count, ppos, text, len);
}

static ssize_t mfi_debug_write_proc(struct file *file, const char __user *buf, size_t count, loff_t *ppos)
{
	return count;
}

static const struct file_operations mfi_debug_fops = {
	.read = mfi_debug_read_proc,
	.write = mfi_debug_write_proc,
};

int mfi_init_debug_node(void)
{
	mfi_debug_proc_entry = proc_create_data(MFI_PROC_NAME, 0660, NULL, &mfi_debug_fops, NULL);
	if (!mfi_debug_proc_entry) {
		pr_err("create_proc_entry %s FAILED!", MFI_PROC_NAME);
		return -1;
	}
	return 0;
}

void mfi_deinit_debug_node(void)
{
	if (mfi_debug_proc_entry)
		remove_proc_entry(MFI_PROC_NAME, NULL);
}

static int mfi_i2c_probe(struct i2c_client *client, const struct i2c_device_id *id)
{
	pr_err("<mfi_i2c_probe> -> enter \n");

	mfi_encrypt = devm_kzalloc(&client->dev, sizeof(*mfi_encrypt), GFP_KERNEL);
	if (!mfi_encrypt)
		return -ENOMEM;

	mfi_encrypt->dev = &client->dev;
	mfi_encrypt->client = client;
	i2c_set_clientdata(client, mfi_encrypt);

	/* as in the stock driver, a missing /proc node does not fail the probe */
	mfi_init_debug_node();

	pr_err("<mfi_i2c_probe> -> done \n");
	return 0;
}

static int mfi_i2c_remove(struct i2c_client *client)
{
	return 0;
}

static int mfi_suspend(struct i2c_client *client, pm_message_t mesg)
{
	pr_err("<mfi_suspend> -> done \n");
	return 0;
}

static int mfi_resume(struct i2c_client *client)
{
	pr_err("<mfi_resume> -> done \n");
	return 0;
}

static const struct i2c_device_id mfi_id[] = {
	{ "mfi_encrypt", 0 },
	{ }
};

static const struct of_device_id mfi_of_match[] = {
	{ .compatible = "jancar,mfi_encrypt" },
	{ }
};

static struct i2c_driver mfi_i2c_driver = {
	.probe = mfi_i2c_probe,
	.remove = mfi_i2c_remove,
	.suspend = mfi_suspend,
	.resume = mfi_resume,
	.driver = {
		.name = "mfi_encrypt",
		.of_match_table = mfi_of_match,
	},
	.id_table = mfi_id,
};

module_i2c_driver(mfi_i2c_driver);

MODULE_DESCRIPTION("Jancar anti-copy check (/proc/mfi_encrypt)");
MODULE_LICENSE("GPL");
