/* QEMU user-mode framebuffer and touch tests, without a display or devices. */
#define _start unused_start
#include "bootmenu.c"
#undef _start

static u8 frame[UI_MAX_PIXELS*4+1280*16] __attribute__((aligned(4)));
#define CHECK(x) do { if(!(x))sys(SYS_exit,__LINE__,0,0,0); } while(0)

static void check_display(u32 width,u32 height,int portrait,u32 depth){
 xres=portrait?height:width;
 yres=portrait?width:height;
 bpp=depth;
 stride=xres*(depth/8)+16;
 CHECK(!select_layout()&&rot==(u32)portrait&&!offx&&!offy);
 CHECK((u32)ui->w==width&&(u32)ui->h==height);
 var[V_ROFF]=16;var[V_GOFF]=8;var[V_BOFF]=0;
 px_setup();
 for(int i=0;i<SPR_COUNT;i++){
  const struct spr *s=&ui->sprites[i];
  CHECK(s->x>=0&&s->y>=0&&s->x+s->w<=ui->w&&s->y+s->h<=ui->h);
  CHECK(s->off+s->n<=sizeof ui_rle/sizeof *ui_rle);
  int pixels=0;
  for(u32 j=0;j<s->n;j++)pixels+=1+(ui_rle[s->off+j]>>24);
  CHECK(pixels==s->w*s->h);
 }
 draw(1500);
 CHECK(lb[ui->py*width+ui->px+ui->pw/2-1]==COL_ACC);
 CHECK(lb[ui->py*width+ui->px+ui->pw/2]!=COL_ACC);
 CHECK(touch_card(-1)==-1&&touch_card(0)==-1&&touch_card(600)==-1);
 for(int i=0;i<3;i++){
  const struct spr *s=&ui->sprites[SPR_CARD0_P+i];
  CHECK(touch_card((s->y+s->h/2)*600/ui->h)==i);
  CHECK(touch_card((s->y+s->h+5)*600/ui->h)==-1);
 }
 memset(frame,0x55,stride*yres);
 present_to(frame);
 /* Check the whole logical image against the physical scanlines, including the edges. */
 for(u32 y=0;y<height;y++)for(u32 x=0;x<width;x++){
  u8 *row=frame+(portrait?x:y)*stride;
  u32 col=portrait?height-1-y:x,c=lb[y*width+x];
  if(depth==32)CHECK(((u32*)row)[col]==(0xff000000|c));
  else CHECK(((u16*)row)[col]==cvt16(c));
 }
 for(u32 y=0;y<yres;y++)for(u32 x=stride-16;x<stride;x++)CHECK(frame[y*stride+x]==0x55);
}

void _start(void){
 for(int rot90=0;rot90<2;rot90++)for(int depth=16;depth<=32;depth+=16){
  check_display(1024,600,rot90,depth);
  check_display(1280,720,rot90,depth);
  check_display(1280,800,rot90,depth);
 }
 xres=800;yres=480;CHECK(select_layout()<0);
 xres=1366;yres=768;CHECK(!select_layout()&&offx==171&&offy==84);
 sys(SYS_exit,0,0,0,0);
}
