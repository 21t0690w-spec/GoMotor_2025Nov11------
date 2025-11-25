#include "include.hpp"
struct timeval Current_Time;

// サウンド（WAV再生）
// void Sound_WAV(const char *filename)
// {
// 	int tmp;
// 	char buff[64];

// 	if (WAV.option)
// 	{
// 		strcpy(buff, "aplay -q ../files/"); // 通常の場合
// 		// sudoだと動かない場合は，aplay -L でデバイスを調べ指定する
// 		// strcpy(buff,"aplay -q -D plughw:CARD=PCH,DEV=3 ../files/");
// 		strcat(buff, filename);
// 		tmp = system(buff);
// 	}
// }

// 現在の時間をTimeにセット
void Get_Current_Time(struct timeval *Set_Time)
{
	gettimeofday(Set_Time, NULL);
}

// 時間からの経過時間[ms]を返す
// 使用例：
//    Get_Current_Time(&(PUB.settime));
//    if(Elapsed_Time_ms(PUB.settime)>1000){...}
long Elapsed_Time_ms(struct timeval Set_Time)
{
	long Elapsed_Time;

	gettimeofday(&Current_Time, NULL);
	Elapsed_Time = (Current_Time.tv_sec - Set_Time.tv_sec) * 1000 +
				   (Current_Time.tv_usec - Set_Time.tv_usec) * 0.001;
	return Elapsed_Time;
}

// Set_Time[ms]後の時間を目標時間にセット
void Set_Target_Time(struct timeval *Target_Time, long Set_Time)
{
	struct timeval Current_Time;
	long sec = 0.001 * Set_Time;

	gettimeofday(&Current_Time, NULL);
	Target_Time->tv_sec = Current_Time.tv_sec + sec;
	Target_Time->tv_usec = Current_Time.tv_usec + 1000 * (Set_Time - 1000 * sec);
}

// 目標時間までの残り時間をmsで戻す（マイナスなら超過時間）
// 使用例：
//   Set_Target_Time(&(PUB.target), 5000);
//   long Time=Remaining_Time_ms(PUB.target);
long Remaining_Time_ms(struct timeval Target_Time)
{
	struct timeval Current_Time;
	long Remaining_Time;

	gettimeofday(&Current_Time, NULL);
	Remaining_Time = (Target_Time.tv_sec - Current_Time.tv_sec) * 1000 +
					 (Target_Time.tv_usec - Current_Time.tv_usec) * 0.001;
	return Remaining_Time;
}

// 正規分布をもつ乱数
double MyRand48(double ave, double sigma)
{
	double a, b, value;

	a = drand48();
	b = drand48();
	value = sigma * sqrt(-2. * log(a)) * sin(2. * M_PI * b) + ave;
	return value;
}

// 指定したミリ秒数だけ待機
void Delay_ms(unsigned int time_ms)
{
	int i1, tmp = 0.1 * time_ms;

	for (i1 = 0; i1 < tmp; i1++)
		usleep(10000);
}

// 文字列チェック(同じなら１、異なるなら０を返す)
int Check_Str(const char str1[], const char str2[])
{
	if (!strcmp(str1, str2))
		return 1;
	else
		return 0;
}

// -PI<角度(rad)<+PI になるよう補正
double Modify_Radian(double rad)
{
	while (rad > +M_PI)
		rad -= 2.0 * M_PI;
	while (rad < -M_PI)
		rad += 2.0 * M_PI;
	return rad;
}

// -180<角度(°)<+180 になるよう補正
double Modify_Degree(double deg)
{
	while (deg > +180.0)
		deg -= 360.0;
	while (deg < -180.0)
		deg += 360.0;
	return deg;
}

// printf で表示する文字に色をつける
void SetTextColor(enum Text_Color t_color, enum Text_Color b_color)
{
	char commands[16];

	switch (t_color)
	{
	case T_black:
		strcpy(commands, "\x1b[30m");
		break;
	case T_red:
		strcpy(commands, "\x1b[31m");
		break;
	case T_green:
		strcpy(commands, "\x1b[32m");
		break;
	case T_yellow:
		strcpy(commands, "\x1b[33m");
		break;
	case T_blue:
		strcpy(commands, "\x1b[34m");
		break;
	case T_mazenda:
		strcpy(commands, "\x1b[35m");
		break;
	case T_cyan:
		strcpy(commands, "\x1b[36m");
		break;
	case T_white:
		strcpy(commands, "\x1b[37m");
		break;
	case RESET:
		strcpy(commands, "\x1b[39m");
		break;
	default:
		break;
	}
	switch (b_color)
	{
	case B_black:
		strcat(commands, "\x1b[40m");
		break;
	case B_red:
		strcat(commands, "\x1b[41m");
		break;
	case B_green:
		strcat(commands, "\x1b[42m");
		break;
	case B_yellow:
		strcat(commands, "\x1b[43m");
		break;
	case B_blue:
		strcat(commands, "\x1b[44m");
		break;
	case B_mazenda:
		strcat(commands, "\x1b[45m");
		break;
	case B_cyan:
		strcat(commands, "\x1b[46m");
		break;
	case B_white:
		strcat(commands, "\x1b[47m");
		break;
	case RESET:
		strcat(commands, "\x1b[49m");
		break;
	default:
		break;
	}
	printf("%s", commands);
}

// Error表示
void PrintError(const char mode[], const char message[])
{
	printf("\x1b[41m[%s :E]: %s\x1b[0m\n", mode, message);
}

// 情報表示
void PrintInfo(const char mode[], const char message[])
{
	printf("\x1b[32m[%s :I]: %s\x1b[0m\n", mode, message);
}

// 一般的な表示
void MyPrint(const char message[],
			 enum Text_Color t_color, enum Text_Color b_color)
{
	SetTextColor(t_color, b_color);
	printf("%s\x1b[0m\n", message);
}

// 文字列の入れ替え
void Replace_string(char a[64], char b[64])
{
	char tmp[64];

	strcpy(tmp, a);
	strcpy(a, b);
	strcpy(b, tmp);
}

// 整数の入れ替え
void Replace_int(int *a, int *b)
{
	int tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

// 日時の古い順にソート
void Sort_FileName(int num, char filename[][32])
{
	int i1, i2, Mon[99], count = 0;
	char tmp[64];
	const char *month[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
						   "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};

	if (num >= 99)
		PrintError("Sort_FileName", "Num Over!");
	for (i1 = 0; i1 < num; i1++)
	{
		if (filename[i1][0] >= '0' && filename[i1][0] <= '9' &&
			filename[i1][1] >= '0' && filename[i1][1] <= '9' &&
			filename[i1][2] >= '0' && filename[i1][2] <= '9' &&
			filename[i1][3] >= '0' && filename[i1][3] <= '9')
		{
			for (i2 = 0; i2 < 3; i2++)
				tmp[i2] = filename[i1][i2 + 5];
			for (i2 = 0; i2 < 12; i2++)
			{
				if ((strncmp(tmp, month[i2], 3)) == 0)
				{
					Mon[i1] = i2 + 1;
				}
			}
			// Apr → 004
			sprintf(tmp, "%d", Mon[i1]);
			filename[i1][5] = '0';
			if (Mon[i1] < 10)
			{
				filename[i1][6] = '0';
				filename[i1][7] = tmp[0];
			}
			else
			{
				filename[i1][6] = tmp[0];
				filename[i1][7] = tmp[1];
			}
		}
		else
		{
			Mon[i1] = 0;
			count++;
		}
	}

	// Sort
	for (i1 = 0; i1 < num - 1; i1++)
	{
		for (i2 = i1 + 1; i2 < num; i2++)
		{
			if (strcmp(filename[i1], filename[i2]) > 0)
			{
				Replace_string(filename[i1], filename[i2]);
				Replace_int(&Mon[i1], &Mon[i2]);
			}
		}
	}
	// 004 → Apr
	for (i1 = 0; i1 < num; i1++)
	{
		if (Mon[i1])
		{
			for (i2 = 0; i2 < 3; i2++)
			{
				filename[i1][i2 + 5] = month[Mon[i1] - 1][i2];
			}
		}
	}
	// 名前付きを上げる
	for (i1 = num - count; i1 < num; i1++)
	{
		for (i2 = 0; i2 < num - count; i2++)
		{
			Replace_string(filename[i1 - i2], filename[i1 - i2 - 1]);
		}
	}
}

// Read File の選択
void Select_Read_File(void)
{
	DIR *dir;
	struct dirent *dp;
	char Read_FileNames[99][32];
	int i1, ret, count = 0, tmp;

	dir = opendir(PUB.path);
	for (dp = readdir(dir); dp != NULL; dp = readdir(dir))
	{
		for (i1 = 0; *(dp->d_name + i1) != '\0'; i1++)
		{
			if (*(dp->d_name + i1) == '_' && *(dp->d_name + i1 + 1) == 'B' &&
				*(dp->d_name + i1 + 2) == 'M' && *(dp->d_name + i1 + 3) == 'P')
			{
				strcpy(Read_FileNames[count], dp->d_name);
				Read_FileNames[count][i1] = '\0';
				count++;
			}
		}
	}
	closedir(dir);

	Sort_FileName(count, Read_FileNames);
	for (i1 = 0; i1 < count; i1++)
	{
		printf("%2d: %s\n", i1 + 1, Read_FileNames[i1]);
	}

	do
	{
		printf("\n  Select Number : ");
		ret = scanf("%d", &tmp);
		if (tmp > 0 && tmp <= count)
		{
			ret = 999;
		}
		else if (ret <= 0)
		{
			PrintError("Number", "input please!");
			exit(1);
		}
		else
		{
			PrintError("Number", "input again!");
		}
	} while (ret != 999);

	ret = sprintf(PUB.Read_FileName, "%s", Read_FileNames[tmp - 1]);
	printf("\n");
}


// Ring Bufferへの書き込み (溢れたら上書き)
int enqueue(_queue *que, double enq_data, int idx)
{
	if (que->num < QUEUE_SIZE)
	{
		que->data[(que->head + que->num) % QUEUE_SIZE][idx] = enq_data;
		que->num++;
		return 1;
	}
	else
	{
		que->head = (que->head + 1) % QUEUE_SIZE;
        que->data[(que->head + que->num - 1) % QUEUE_SIZE][idx] = enq_data;
		return 0;
	}
}


// Ring Bufferからの読み出し
int dequeue(_queue *que, double *deq_data, int idx)
{
	int d;
	if (que->num > INV.TimeGap)
	{
		*deq_data = que->data[que->head][idx];
		que->head = (que->head + 1) % QUEUE_SIZE;
		que->num--;
		return 1;
	}
	else
	{
		return 0;
	}
}





