#include "include.hpp"

// オプションエラー時の表示
void Option_Error(void)
{
  printf("Usage: sudo ./main [GMT][DSC][HWT]\n");
  printf("\t [GMT]=>\t0:不使用　\t1:使用　\t2:ログ保存　\t3:ログ再生\n");
  printf("\t [DSC]=>\t0:不使用　\t1:ds4drv不使用 \t2:ds4drv使用\n");
  printf("\t [HWT]=>\t0:不使用　\t1:使用　\t2:ログ保存　\t3:ログ再生\n");

  printf("\n");
  printf("使用例：「sudo ./main 111」\n");
  exit(1);
}

// オプション判定 ＋ 日付取得
void Init_Option(int ac, char *av[])
{
  int i1=0;
  char c;
  long seed;
  time_t now=time(NULL);
  struct tm *pnow=localtime(&now);
  const char *month[]={"Jan","Feb","Mar","Apr","May","Jun",
		       "Jul","Aug","Sep","Oct","Nov","Dec"};

  seed=now%1000;
  printf("Seed=%ld\n",seed);
  srand48(seed);
  sprintf(PUB.Write_FileName,"%s%02d-%02d%02d",
	  month[pnow->tm_mon],pnow->tm_mday,pnow->tm_hour,pnow->tm_min);
  strcpy(PUB.path, "../data/");

  c=av[1][i1++]; // GoMotor
  if(c<'0'||c>'3') Option_Error();
  else             GMT.option=c-0x30;

  c=av[1][i1++]; // DualShock4 or DualSense
  if(c<'0'||c>'2') Option_Error();
  else             DSC.option=c-0x30;

  c=av[1][i1++]; // HWT
  if(c<'0'||c>'3') Option_Error();
  else             HWT.option=c-0x30;

}

// 変数の初期化
void Init_Values(void)
{
  int i1;

  PUB.timer=0; PUB.log=0;
  gettimeofday(&(PUB.start),NULL); // タイムスタンプの基準

  PUB.state=Pause;
  if(GMT.option!=3) PUB.state=Pause;
  else              PUB.state=Run;

  for(i1=0;i1<10;i1++) PUB.device[i1]=0; // deviceの使用有無

  //着座：5.61, 3.76
  GMT.tPos[0]=5.61;
  GMT.tPos[1]=3.76;
}

// いろいろ初期化 ＋ マルチスレッドの開始
void Setup(int *ac, char *av[])
{
  if(*ac>1) Init_Option(*ac,av);
  else      Option_Error();

  Init_Values();
  Init_DSC("/dev/input/js0");
  Init_GMT("/dev/ttyUSB3");
  Init_HWT("/dev/ttyUSB4");
  GMT.nV = 0.0;

}
