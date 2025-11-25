#include "include.hpp"
SerialPort serial("/dev/ttyUSB3");

#define GMT_W 0.1775                 // ２つの車輪の接地点間の距離の半分[m]
#define WHEEL 0.162                  // 車輪の半径[m]
#define GMT_COEFFICIENT 1  // rpm変換の定数[rad/s]
#define GMT_kL 0.0018849555921538759 // 1パルスで進む距離(左)[mm]
#define GMT_kR 0.0018849555921538759 // 1パルスで進む距離(右)[mm]

// モータの位置制御
void GMT_Position(void)
{
  int i1;
  
  if(GMT.option==0 || GMT.option==3) return;
  for(i1=0;i1<2;++i1){
    GMT.cmd[i1].kp = 1.0;  // 位置制御ゲイン
    GMT.cmd[i1].kd = 0.0;  // 速度制御ゲイン
    GMT.cmd[i1].q  = GMT.tPos[i1];  // 位置制御[rad]/6.33
    GMT.cmd[i1].dq = 0.0;  // 速度制御
    GMT.cmd[i1].tau = 0.8; // トルク
  }
}

// モータのトルク保持
void GMT_Torque(void)
{
  int i1;
  
  if(GMT.option==0 || GMT.option==3) return;
  for(i1=0;i1<2;++i1){
    GMT.cmd[i1].kp = 0.0;  // 位置制御ゲイン
    GMT.cmd[i1].kd = 0.2;  // 速度制御ゲイン
    GMT.cmd[i1].q  = 0.0;  // 位置制御[rad] 6.33は減速比
    GMT.cmd[i1].dq = 0.0;  // 速度制御
    GMT.cmd[i1].tau = 0.2; // トルク
  }
}

// ロボットの速度と角速度を左右のモータ回転に変換
void Moving(double output_v, double output_w)
{
  unsigned char buff_L[8], buff_R[8];
  int i1,LnW, RnW;

  if(GMT.option==0 || GMT.option==3) return;
  for(i1=0;i1<2;++i1){
    GMT.cmd[i1].kp = 0.0;  // 位置制御ゲイン
    GMT.cmd[i1].kd = 0.1;  // 速度制御ゲイン
    GMT.cmd[i1].q  = 0.0;  // 位置制御[rad] 6.33は減速比
    GMT.cmd[i1].dq = 0.0;  // 速度制御
    GMT.cmd[i1].tau = 0.0; // トルク
  }

  LnW=(int)(+GMT_COEFFICIENT*(output_v+GMT_W*output_w)/WHEEL);
  RnW=(int)(-GMT_COEFFICIENT*(output_v-GMT_W*output_w)/WHEEL);

  if(LnW<-4000) LnW=-4000;	// 最低速度
  if(LnW>+4000) LnW=+4000;	// 最高速度
  GMT.cmd[0].dq = LnW*queryGearRatio(MotorType::GO_M8010_6);

  if(RnW<-4000) RnW=-4000;	// 最低速度
  if(RnW>+4000) RnW=+4000;	// 最高速度
  GMT.cmd[1].dq = RnW*queryGearRatio(MotorType::GO_M8010_6);
}

void Get_GMT(int flag)
{
  int i1;

  if(GMT.option==0) return;
  for(i1=0;i1<2;++i1){
    serial.sendRecv(&(GMT.cmd[i1]),&(GMT.data[i1]));
    /**
    printf("motor.q[%d]=%lf\n",i1,GMT.data[i1].q);
    printf("motor.temp[%d]=%d\n",i1,GMT.data[i1].temp);
    printf("motor.W[%d]=%lf\n",i1,GMT.data[i1].dq);
    printf("motor.merror[%d]=%d\n",i1,GMT.data[i1].merror);
    **/
  }
  // printf("Motor( %.2lf, %.2lf)\n",GMT.data[0].q,GMT.data[1].q);
}

// GMT初期化
void Init_GMT(const char device[])
{
  int i1;
  char name[64];

  if(GMT.option==0) return;
  // 変数の初期化
  GMT.nL=GMT.oL=GMT.tmpL=0;
  GMT.nR=GMT.oR=GMT.tmpR=0;

  if(GMT.option==1 || GMT.option==2){
    // PosCtrl, VelCtrl, TorCtrl
    GMT.mode==VelCtrl;
    for(i1=0;i1<2;++i1){
      GMT.cmd[i1].motorType = MotorType::GO_M8010_6;
      GMT.data[i1].motorType = MotorType::GO_M8010_6;
      GMT.cmd[i1].mode = queryMotorMode(MotorType::GO_M8010_6,MotorMode::FOC);
      GMT.cmd[i1].id = i1;   // Motor Number
      GMT.cmd[i1].kp = 0.0;  // 位置制御ゲイン
      GMT.cmd[i1].kd = 0.0;  // 速度制御ゲイン
      GMT.cmd[i1].q  = 0.0;  // 位置制御
      GMT.cmd[i1].dq = 0.0;  // 速度制御
      GMT.cmd[i1].tau = 0.0; // トルク
    }
    // ログファイルの作成
    if(GMT.option==2){
      sprintf(name,"%s%s_GMT.dat",PUB.path,PUB.Write_FileName);
      if((GMT.fp=fopen(name,"w"))==NULL){
	printf("GMT : File Open Error!");
	exit(1);
    } }
  }else{
    // ログファイルの読み込み
    sprintf(name, "%s%s_GMT.dat",PUB.path,PUB.Read_FileName);
    if((GMT.fp=fopen(name,"r"))==NULL){
      printf("GMT : File Open Error!");
      exit(1);
  } }
}

// GMT終了処理
void Close_GMT(void)
{
  int i1;
  
  if(GMT.option==0) return;
  for(i1=0;i1<2;++i1){
      GMT.cmd[i1].kd = 0.0;
      GMT.cmd[i1].dq = 0.0;
      serial.sendRecv(&(GMT.cmd[i1]),&(GMT.data[i1]));
  }
  
  if(GMT.option== 1 || GMT.option==2){
    close(GMT.fd);
  }
  // ファイルを閉じる
  if(GMT.option!=1) fclose(GMT.fp);
}
