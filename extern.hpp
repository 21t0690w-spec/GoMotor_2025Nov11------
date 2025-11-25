#define QUEUE_SIZE 85					// 最大データ数　過去１秒分


//=============== enum ===============//
enum Text_Color
{
	T_black,
	T_red,
	T_green,
	T_yellow,
	T_blue,
	T_mazenda,
	T_cyan,
	T_white,
	B_black,
	B_red,
	B_green,
	B_yellow,
	B_blue,
	B_mazenda,
	B_cyan,
	B_white,
	RESET
}; // Tは文字色, Bは背景色


enum Prog_State { Run, Pause, PreRun, End };
typedef enum { PosCtrl, VelCtrl, TorCtrl } GMT_Mode;

  typedef struct
{
	double R, P, Y;
} _RPY;
typedef struct
{
	double X, Y, Z;
} _XYZ;
typedef struct
{
	int head;
	int num;
	double data[QUEUE_SIZE][5];
} _queue;


struct _PUB {
  FILE *fp;
  enum Prog_State state;
  char path[16], Read_FileName[32], Write_FileName[32],TimeName[32];
  long timer,log;
  int device[10];
  struct timeval start;
};
extern struct _PUB PUB;

// for GoMotor
struct _GMT {
  FILE *fp;
  int fd,option;
  GMT_Mode mode;
  MotorCmd cmd[2];
  MotorData data[2];
  long nL,nR,oL,oR,tmpL,tmpR;
  double nV,oV,nW,oW;
  double tPos[2];
};
extern struct _GMT GMT;

// for OpenGL
struct _OGL {
  int option,mode;		// 使用の有無，2D/3D
  Display *dpy;
  Window win;
  GLXContext ctx;
  GLUquadricObj *obj;		// 立体描画のための変数
  int w,h;			// 画面サイズ
  int cx,cy,L,R;		// マウスのドラッグ開始位置とクリック状態
  double sx,sy,init_sx,init_sy;	// マウスの絶対位置→ウィンドウ内での相対位置の換算係数
  double cq[4],tq[4];		// 回転の初期値とドラッグ中の回転 (クォータニオン)
  double rt[16];		// 回転の変換行列
  double size2,size3;		// ２次元と３次元地図のサイズ
  double posX,posY,posZ;
};
extern struct _OGL OGL;

// DualShock4 & DualSense用変数
// Dual Series Controller (DSC)
struct _DSC {
  int fd,option;
  struct js_event js;
  int *axis,num_axis,num_buttons;
  char *button,name[99];
  bool axis_flag,button_flag;

  char Square,Cross,Circle,Triangle,L1,R1,L2,R2,Share,Options,PS,Pad,Up,Down,Left,Right,L_horizontal,L_vertical,R_horizontal,R_vertical;
  int Acc[3],Gyro[3];
};
extern struct _DSC DSC;


// for HWT905
struct _HWT
{
	int option, fd;
	pthread_t thread_id;
	FILE *fp, *fp_value;
	struct termios tty;

	char in[99], out[499], tmp[499];
	long nStamp, oStamp, tStamp; // タイムスタンプ
	_RPY nAng, oAng, tmpAng;	 // 角度
	_XYZ nAcc, oAcc, tmpAcc;	 // 加速度
	_XYZ nMag, oMag, tmpMag;	 // 地磁気
	_RPY nGyr, oGyr, tmpGyr;	 // 角速度
	double ndO, odO;			 // ヨー角変化分
	double nPdO, oPdO;			 // ピッチ角変化分
	double nddO, oddO;			 // 角加速度
};
extern struct _HWT HWT;

// for Inverted control
struct _INV
{
	int option, fd;
	pthread_t thread_id;
	FILE *fp, *fp2, *fp3;

	long log;							// INV用のPUB.logの代わり
	long nStamp, oStamp, tStamp;		// タイムスタンプ
	double stay = 0;					// その場静止用の補正値
	double count = 0;					// PreRunの最初を弾くためのカウンタ
	double refState_O = 0; 				// 目標の角度
	double refState_dO = 0;				// 目標の角速度
	double refState_dPhi = 0;			// 目標のタイヤの角速度（制御式に入れる）
	double TargetSpeed = 0;				// 目標のタイヤの角速度（DSC or Actionからの入力）
	double i = 0;						// 角加速度計算回数カウンタ
	int flag = 0;						// Get_Sensorsのフラッグ
	double Est_a, Est_b;				// パラメータ推定用
	double n_ddPhi, o_ddPhi;			// モータへの指令値
	double n_ddO, o_ddO;				// 角加速度計算用
	_queue EstParam;					// パラメータ推定用のリングバッファ
	int TimeGap = 5;					// リングバッファの何個前のデータを取るか
	double stay_O = 0;					// その場で静止させるための角度入力

	// HWT用
	long nStampH, oStampH, tStampH; 	// タイムスタンプ
	_RPY nAng, oAng;	 				// 角度
	_XYZ nAcc, oAcc;	 				// 加速度
	_XYZ nMag, oMag;	 				// 地磁気
	_RPY nGyr, oGyr;					// 角速度
	double ndO, odO;					// ヨー角変化分
	double nPdO, oPdO;				 	// ピッチ角変化分
	double nddO, oddO;			 		// 角加速度
	double Pitch_Correction;		 	// ピッチ角０点補正値
	int HWT_flag = 0;					// DSCの入力判定用
};

extern struct _INV INV;



