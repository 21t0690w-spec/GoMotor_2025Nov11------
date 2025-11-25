#include <math.h>
#include <time.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <termios.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/time.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <dirent.h>

#include <sys/types.h>           // ファイル操作
#include <sys/stat.h>


#include <linux/joystick.h>                     // DualShock4用
#include <X11/Xlib.h>                           // 以下，Open GL用
#include <X11/keysym.h>
#include <GL/gl.h>
#include <GL/glx.h>
#include <GL/glu.h>

// for GoMotor
#include "./SubFiles/SerialPort.h"
#include "./SubFiles/unitreeMotor.h"

#include "extern.hpp"

#define RtoD 57.29578
#define DtoR 0.0174532

// GoMotor.cpp
extern void GMT_Position(void);
extern void GMT_Torque(void);
extern void Moving(double output_v, double output_w);
extern void Get_GMT(int flag);
extern void Init_GMT(const char device[]);
extern void Close_GMT(void);

// DualSeries.cpp
extern void Init_DSC(const char device[]);
extern void Close_DSC(void);

// main.cpp
extern void Get_Sensors(void);
extern int main(int ac, char *av[]);

// public.c
extern void Sound_WAV(const char *filename);
extern void Get_Current_Time(struct timeval *Set_Time);
extern long Elapsed_Time_ms(struct timeval Set_Time);
extern void Set_Target_Time(struct timeval *Target_Time, long Set_Time);
extern long Remaining_Time_ms(struct timeval Target_Time);
extern double MyRand48(double ave, double sigma);
extern void Delay_ms(unsigned int time_ms);
extern int Check_Str(const char str1[], const char str2[]);
extern double Modify_Radian(double rad);
extern double Modify_Degree(double deg);
extern void SetTextColor(enum Text_Color t_color, enum Text_Color b_color);
extern void PrintError(const char mode[], const char message[]);
extern void PrintInfo(const char mode[], const char message[]);
extern void MyPrint(const char message[], enum Text_Color t_color, enum Text_Color b_color);
extern void Replace_string(char a[64], char b[64]);
extern void Replace_int(int *a, int *b);
extern void Sort_FileName(int num, char filename[][32]);
extern void Select_Read_File(void);
 extern int enqueue(_queue *que, double enq_data, int idx);
 extern int dequeue(_queue *que, double *deq_data, int idx);

// setup.cpp
extern void Option_Error(void);
extern void Init_Option(int ac, char *av[]);
extern void Init_Values(void);
extern void Setup(int *ac, char *av[]);

// HWT905.cpp
extern void Reset_Angle_HWT(void);
extern int Read_HWT(void);
extern void Get_HWT(int flag);
extern void Get_HWT_INV(int flag);
extern void Init_HWT(const char device[]);
extern void Close_HWT(void);
extern void Print_HWT(void);

// Inverted.cpp
extern void Init_INV(void);
extern void Close_INV(void);
extern void INV_Standing(void);
extern void INV_SpeedCtl(double tgsp);
extern void INV_ConstddPhi();
extern void Init_Pitch(int flag);
extern void INV_EstParam(void);
extern void INV_EstParam_DSM(void);
extern void INV_enqueue(void);
extern void INV_Stay(void);
extern void Change_param(double new_a, double new_b, int flag);
