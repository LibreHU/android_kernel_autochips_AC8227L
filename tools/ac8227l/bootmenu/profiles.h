/* Included by PID 1 and the ARM test harness. Only the harness uses relative paths. */
enum profile { UNKNOWN, R21, R80, INCONSISTENT };

static enum profile vendor_profile(void)
{
 char prop[1024];
 if(rdfile(PROBE "/build.prop",prop,sizeof prop)<=0)return UNKNOWN;
 if(!has_line(prop,"ro.board.platform=ac8227l"))return INCONSISTENT;
 int a=has_line(prop,"ro.vendor.build.date.utc=1715039846");
 int b=has_line(prop,"ro.vendor.build.date.utc=1763423794");
 if(a==b)return INCONSISTENT;
 int fd=op(PROBE "/etc/init/init.jancar.rc",O_RDONLY|O_CLOEXEC|O_NONBLOCK|0100000/*O_NOFOLLOW*/);
 cl(fd);
 if(a&&fd==-2/*ENOENT*/)return R21;
 if(b&&fd>=0)return R80;
 return INCONSISTENT;
}

/* The panel identifies the two known pairings only when VENDOR cannot be read. */
static enum profile select_profile(enum profile vendor,char *cmdline)
{
 if(vendor!=UNKNOWN)return vendor;
 for(char *p=cmdline;*p;p++)if(*p==' '||*p=='\t')*p='\n';
 int lvds=has_line(cmdline,"lcm_index=1");
 int mipi=has_line(cmdline,"lcm_index=0");
 if(lvds==mipi)return UNKNOWN;
 return lvds?R21:R80;
}

/* All changes are in rootfs. Replace the running menu last, including on 80R6. */
static int restore_profile(enum profile selected)
{
 if(selected!=R21&&selected!=R80)return -1;
 static const char *const paths[][2]={
  {ROOT "/init.80r6",ROOT "/init.stock"},
  {ROOT "/sbin/charger.80r6",ROOT "/sbin/charger"},
  {ROOT "/init.rc.80r6",ROOT "/init.rc"},
  {ROOT "/ueventd.rc.80r6",ROOT "/ueventd.rc"}
 };
 for(unsigned i=0;i<sizeof paths/sizeof paths[0];i++){
  if(selected==R80){
   if(sys(SYS_rename,paths[i][0],paths[i][1],0,0)<0)return -1;
  }else if(sys(SYS_unlink,paths[i][0],0,0,0)<0)return -1;
 }
 if(selected==R80&&sys(SYS_unlink,ROOT "/init.jancar.rc",0,0,0)<0)return -1;
 return sys(SYS_rename,ROOT "/init.stock",ROOT "/init",0,0);
}
