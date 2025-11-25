#include "include.hpp"

struct _GMT GMT;
struct _DSC DSC;
struct _PUB PUB;
struct _OGL OGL;
struct _HWT HWT;
struct _INV INV;



//倒立：8.1,0.66
//着座：5.61, 3.76

// マルチスレッド以外をここで終了
void Close_All(void)
{
  Close_GMT();
  if (HWT.option == 3)
  {
    Close_HWT();
  }
}

// センサ情報取得
void Get_Sensors(int flag)
{
  Get_GMT(flag);
  Get_HWT(flag);
}

// メインとなる関数
int main(int ac, char *av[])
{
  Setup(&ac,av);
  do{
    if(GMT.mode==VelCtrl) Moving(GMT.nV,GMT.nW);
    if(GMT.mode==PosCtrl) GMT_Position();
    if(GMT.mode==TorCtrl) GMT_Torque();
    Get_Sensors(0);
    usleep(99000);
  }while(PUB.state!=End);
  Close_All();
  return 0;
}
