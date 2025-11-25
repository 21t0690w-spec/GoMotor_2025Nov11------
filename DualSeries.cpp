#include "include.hpp"
pthread_t DSC_id; // for Multi-Thread

void Print_DSC(void)
{
  int Flag=0;
  
  if(DSC.axis_flag){
    if(DSC.option==1){
      if(DSC.Square && DSC.Cross){ // 加速度センサ
	// Acc[0]:コントローラ左方向が正方向
	// Acc[1]:コントローラ手前方向が正方向
	// Acc[2]:コントローラ上方向が正方向
	printf("Acc(% 7d,% 7d,% 7d)\n",DSC.Acc[0],DSC.Acc[1],DSC.Acc[2]);
      }
      if(DSC.Circle && DSC.Triangle){ // ジャイロ（角速度センサ）
	// Gyro[0]:手前から見て右回り：＋、左回り：ー
	// Gyro[1]:上から見て左回り：ー、右回り：＋
	// Gyro[2]:ライトバー側を上げる：ー, 下げる：＋
	printf("Gyro(% 7d,% 7d,% 7d)\n",DSC.Gyro[0],DSC.Gyro[1],DSC.Gyro[2]);
    } }
    // アナログスティック
    if(abs(DSC.L_horizontal)>0 || abs(DSC.L_vertical)>0 ||
       abs(DSC.R_horizontal)>0 || abs(DSC.R_vertical)>0){
      printf("L_stick(% 4d,% 4d), R_stick(% 4d,% 4d)\n",
	     DSC.L_horizontal,DSC.L_vertical,
	     DSC.R_horizontal,DSC.R_vertical);
    }
    if(DSC.L2!=-128 || DSC.R2!=-128){ // L2とR2のアナログ値
      printf("L2(% 4d), R2(% 4d)\n",DSC.L2,DSC.R2);
    }
  }
  if(DSC.button_flag){
    if(DSC.Square)	printf("□,");
    if(DSC.Cross)	printf("×,");
    if(DSC.Circle)	printf("◯,");
    if(DSC.Triangle)	printf("△,");
    if(DSC.L1)		printf("L1,");
    if(DSC.R1)		printf("R1,");
    if(DSC.Share)	printf("Share,");
    if(DSC.Options)	printf("Options,");
    if(DSC.PS)		printf("PS,");
    if(DSC.Pad)		printf("Touchpad,");
    if(DSC.Left)	printf("Left,");
    if(DSC.Right)	printf("Right,");
    if(DSC.Up)		printf("Up,");
    if(DSC.Down)	printf("Down,");
  }
  if(DSC.axis_flag){
    if(DSC.Left)	printf("Left,"), Flag=1;
    if(DSC.Right)	printf("Right,"), Flag=1;
    if(DSC.Up)		printf("Up,"), Flag=1;
    if(DSC.Down)	printf("Down,"), Flag=1;
  }
  if(DSC.button_flag || Flag){
    printf("\n");
  }    
}

// 不感帯：絶対値が8以下は0に変更
// ... -3,-2,-1,0,0,0, ... 0,0,0,1,2,3 ...
int Dead_Zone(int value)
{
  if(value<0){
    value=(value>-8)?0:value+7;
  }else{
    value=(value<+8)?0:value-7;
  }
  return value;
}

void Check_Button(void)
{
  if(DSC.option==1){ // Wired for DualShock4 or DualSense
    if(DSC.button_flag){
      DSC.Square	= (DSC.button[3])?1:0;
      DSC.Cross		= (DSC.button[0])?1:0;
      DSC.Circle	= (DSC.button[1])?1:0;
      DSC.Triangle	= (DSC.button[2])?1:0;
      DSC.L1		= (DSC.button[4])?1:0;
      DSC.R1		= (DSC.button[5])?1:0;
      DSC.Share		= (DSC.button[8])?1:0;
      DSC.Options	= (DSC.button[9])?1:0;
      DSC.PS		= (DSC.button[10])?1:0;
    }
    if(DSC.axis_flag){
      DSC.L_horizontal	= Dead_Zone(+DSC.axis[0]>>8);
      DSC.L_vertical	= Dead_Zone(-DSC.axis[1]>>8);
      DSC.R_horizontal	= Dead_Zone(+DSC.axis[3]>>8);
      DSC.R_vertical	= Dead_Zone(-DSC.axis[4]>>8);
      DSC.L2		= DSC.axis[2]>>8;
      DSC.R2		= DSC.axis[5]>>8;
      DSC.Left		= (DSC.axis[6]<0)?1:0;
      DSC.Right		= (DSC.axis[6]>0)?1:0;
      DSC.Up		= (DSC.axis[7]<0)?1:0;
      DSC.Down		= (DSC.axis[7]>0)?1:0;
    }
  }else if(DSC.option==2){		// Wireless for DualShock4
    if(DSC.button_flag){
      DSC.Square	= (DSC.button[0])?1:0;
      DSC.Cross		= (DSC.button[1])?1:0;
      DSC.Circle	= (DSC.button[2])?1:0;
      DSC.Triangle	= (DSC.button[3])?1:0;
      DSC.L1		= (DSC.button[4])?1:0;
      DSC.R1		= (DSC.button[5])?1:0;
      DSC.Share		= (DSC.button[8])?1:0;
      DSC.Options	= (DSC.button[9])?1:0;
      DSC.PS		= (DSC.button[12])?1:0;
      DSC.Pad		= (DSC.button[13])?1:0;
    }
    if(DSC.axis_flag){
      DSC.L_horizontal	= Dead_Zone(+DSC.axis[0]>>8);
      DSC.L_vertical	= Dead_Zone(-DSC.axis[1]>>8);
      DSC.R_horizontal	= Dead_Zone(+DSC.axis[2]>>8);
      DSC.R_vertical	= Dead_Zone(-DSC.axis[5]>>8);
      DSC.L2		= DSC.axis[3]>>8;
      DSC.R2		= DSC.axis[4]>>8;
      DSC.Acc[0]	= DSC.axis[6];
      DSC.Acc[1]	= DSC.axis[7];
      DSC.Acc[2]	= DSC.axis[8];
      DSC.Left		= (DSC.axis[9]<0)?1:0;
      DSC.Right		= (DSC.axis[9]>0)?1:0;
      DSC.Up		= (DSC.axis[10]<0)?1:0;
      DSC.Down		= (DSC.axis[10]>0)?1:0;
      DSC.Gyro[0]	= DSC.axis[11];
      DSC.Gyro[1]	= DSC.axis[12];
      DSC.Gyro[2]	= DSC.axis[13];
  } }
}

void *DSC_Thread(void *arg)
{
  int i1,ret;

  do{
    DSC.axis_flag=0; DSC.button_flag=0;
    for(i1=0;i1<20;i1++){ // 20種類の状態を更新
      ret=read(DSC.fd,&(DSC.js),sizeof(struct js_event));
      // see what to do with the event
      switch(DSC.js.type&~JS_EVENT_INIT){
        case JS_EVENT_AXIS:
	  DSC.axis[DSC.js.number]=DSC.js.value;
	  if(DSC.js.value) DSC.axis_flag=1;
	  break;
        case JS_EVENT_BUTTON:
	  DSC.button[DSC.js.number]=DSC.js.value;
	  if(DSC.js.value) DSC.button_flag=1;
	  break;
    } }
    
    Check_Button();
        //Print_DSC();

    // ロボット操縦用
    GMT.oV=GMT.nV; GMT.nV=DSC.L_vertical*0.008;
    GMT.oW=GMT.oW; GMT.nW = 0.0;
    // GMT.nW=DSC.L_horizontal*0.02;
    if(DSC.Square && DSC.Circle) PUB.state=End;
    if(DSC.button_flag){
      //      if(DSC.Cross){ GMT.nV*=2.; GMT.nW*=2.; }
      if(DSC.Cross){
	GMT.mode=PosCtrl;
	//倒立：7.32,1.41
	GMT.tPos[0]=7.32;
	GMT.tPos[1]=1.41;
      }
      if(DSC.Square) { GMT.mode=TorCtrl; }
      if(DSC.Circle) { GMT.mode=VelCtrl; }
      if(DSC.Triangle){
	//	GMT.mode=PosCtrl;
	GMT.tPos[0]=GMT.data[0].q;
	GMT.tPos[1]=GMT.data[1].q;
	printf("Target Pos = %.2lf,%.2lf\n",GMT.tPos[0],GMT.tPos[1]);
      }
    }

    // PSボタンで終了
    if(DSC.PS) PUB.state=End;

    usleep(30000);
    
  }while(PUB.state!=End);
  return 0;
}

void Close_DSC(void)
{
  if(DSC.option){
    printf("Close Multi-thread!\n\n");
    pthread_detach(DSC_id);
    close(DSC.fd);
    exit(1);
  }
}

void Init_DSC(const char device[])
{
  char name[32];

  if(DSC.option){
    if((DSC.fd=open(device,O_RDONLY))==-1)
      printf("Open Error in Init_DSC\n"), exit(1);

    ioctl(DSC.fd,JSIOCGAXES,&(DSC.num_axis));
    ioctl(DSC.fd,JSIOCGBUTTONS,&(DSC.num_buttons));
    ioctl(DSC.fd,JSIOCGNAME(80),&(DSC.name));

    DSC.axis=(int *)calloc(DSC.num_axis,sizeof(int));
    DSC.button=(char *)calloc(DSC.num_buttons,sizeof(char));
    printf("Joystick detected: %s\n\t%d axis\n\t%d buttons\n"
	   ,DSC.name,DSC.num_axis,DSC.num_buttons);
    fcntl(DSC.fd,F_SETFL,O_NONBLOCK);	/* use non-blocking mode */

    if(pthread_create(&(DSC_id),NULL,DSC_Thread,(void *)NULL)){
      printf("Pthread_create Error!\n");
      exit(1);
    }else{
      printf("Start Multi-thread!\n\n");
      printf("For closing, push PS button.\n");
  } }
}
