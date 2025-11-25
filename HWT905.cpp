#include "include.hpp"

// HWTへデータ送信
void send_data(int fd, char *send_buffer, int length)
{
	if (write(fd, send_buffer, length) == -1)
		printf("Send Error in HWT905!\n");
}

// 角度のリセット
void Reset_Angle_HWT(void)
{
	char buff[5];
	int num = 5;

	// Unlock
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x69;
	buff[3] = 0x88;
	buff[4] = 0xB5;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);

	// Reset Angle to Zero!
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x01;
	buff[3] = 0x04;
	buff[4] = 0x00;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);

	// Save and Restart
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x00;
	buff[3] = 0xFF;
	buff[4] = 0x00;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);
}

// ヨー角の自動キャリブレーションに入る閾値の設定
void Set_Calibration_Param(void)
{
	char buff[5];
	int num = 5;

	// Unlock
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x69;
	buff[3] = 0x88;
	buff[4] = 0xB5;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);

	// WZTIMEを500msに設定(マニュアルp.80)
	// 下位2byteが設定する値:500[ms]->0x01F4->F401リトルエンディアン）
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x6E;
	buff[3] = 0xF4;
	buff[4] = 0x01;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);

	// Save and Restart
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x00;
	buff[3] = 0xFF;
	buff[4] = 0x00;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);

	// Unlock
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x69;
	buff[3] = 0x88;
	buff[4] = 0xB5;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);

	// WZSTATICを0.5deg/sに設定(マニュアルp.81)
	// 下位2byteが設定する値:500[/1000deg/s]->0x01F4->F401（リトルエンディアン）
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x6F;
	buff[3] = 0xF4;
	buff[4] = 0x01;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);

	// Save and Restart
	buff[0] = 0xFF;
	buff[1] = 0xAA;
	buff[2] = 0x00;
	buff[3] = 0xFF;
	buff[4] = 0x00;
	send_data(HWT.fd, buff, num);
	Delay_ms(30);
}

// データ受信
int recv_data(int fd, char *recv_buffer, int length)
{
	int has_receive_length = 0;
	while (length - has_receive_length > 0)
	{
		has_receive_length += read(fd, recv_buffer + has_receive_length, length - has_receive_length);
	}
	return length;
}

// 11byteのバッファを解析してデータを配列に格納
void Store_Data(char *buffer)
{
	int i1;
	char chrBuf[100], cTemp;
	signed short sData[4];

	// 11byteのバッファをコピー
	memcpy(&chrBuf[0], buffer, 11);

	// バッファの先頭は0x55であるはず
	if (chrBuf[0] != 0x55)
	{
		printf("Error[0]:%x\r\n", chrBuf[0]);
		return;
	}

	// charは1byteなので取り出した11byteのうち3byte目のメモリをsDataにコピー
	memcpy(&sData[0], &chrBuf[2], 8);

	// CheckSum(11byteのうち10byte目までの和と11byte目と比較)
	cTemp = 0;
	for (i1 = 0; i1 < 10; ++i1)
		cTemp += chrBuf[i1];
	if (cTemp != chrBuf[10])
	{
		printf("Error[10]:%x\r\n", chrBuf[10]);
		return;
	}

	// バッファの2byte目のデータタイプで種類を判別し
	// 3byte目,4byte目,5byte目のデータを格納
	switch (chrBuf[1])
	{
	case 0x51: // Acceleration
		HWT.tmpAcc.X = (float)sData[0] / 32768. * 16. * 9.81;
		HWT.tmpAcc.Y = (float)sData[1] / 32768. * 16. * 9.81;
		HWT.tmpAcc.Z = (float)sData[2] / 32768. * 16. * 9.81;
		break;
	case 0x52: // Angular Velocity
		HWT.tmpGyr.P = (float)sData[0] / 32768. * 2000. / 180 * M_PI;			// 本来はHWT.tmpGyr.Rだが，設置の都合上ロールとピッチを入れ替え
		HWT.tmpGyr.R = (float)sData[1] / 32768. * 2000. / 180 * M_PI;			// 本来はHWT.tmpGyr.Pだが，設置の都合上ロールとピッチを入れ替え
		HWT.tmpGyr.Y = (float)sData[2] / 32768. * 2000. / 180 * M_PI;
		break;
	case 0x53: // Angle
		HWT.tmpAng.P = Modify_Radian((float)sData[0] / 32768. * 180. * DtoR);	// 本来はHWT.tmpAng.Rだが，設置の都合上ロールとピッチを入れ替え
		HWT.tmpAng.R = Modify_Radian((float)sData[1] / 32768. * 180. * DtoR);	// 本来はHWT.tmpAng.Pだが，設置の都合上ロールとピッチを入れ替え
		HWT.tmpAng.Y = Modify_Radian((float)sData[2] / 32768. * 180. * DtoR);
		HWT.tmpAng.P = HWT.tmpAng.P - INV.Pitch_Correction;
		break;
	case 0x54: // Magnetic
		HWT.tmpMag.X = (float)sData[0];
		HWT.tmpMag.Y = (float)sData[1];
		HWT.tmpMag.Z = (float)sData[2];
		break;
	case 0x5F: // Read
		printf("\tHWT RETURN : %lf, %lf, %lf, %lf\n\n",
			   (float)sData[0], (float)sData[1],
			   (float)sData[2], (float)sData[3]);
		break;
	default:
		break;
	}

	// 角加速度を求める
	
}

// 読み込み
int Read_HWT(void)
{
	int s;
	char buff[256];

	if (HWT.option == 0 || HWT.option == 3){
		return -999;
	}

	do
	{
		s = 0;
		// データのスタート(最初が0x55，次に0x50〜0x5Fのどれか)まで空読み
		s += recv_data(HWT.fd, buff, 1);
		if (buff[0] != 0x55)
			continue;
		s += recv_data(HWT.fd, buff + 1, 1);
		if (buff[1] < 0x50 || buff[1] > 0x5F)
			continue;
		// 残りのデータ読込
		s += recv_data(HWT.fd, buff + 2, 11 - 2);
		break;
	} while (PUB.state != End);

	// データの解析と格納
	Store_Data(buff);
	return 0;
}

// HWTセンサで得られた情報表示
void Print_HWT(void)
{
	printf("PUB.Log:%ld", PUB.log);
	printf("Check Stamp:%ld", HWT.nStamp);
	printf("Acc: %6.3f %6.3f %6.3f", HWT.tmpAcc.X, HWT.tmpAcc.Y, HWT.tmpAcc.Z);
	printf("Gyr: %7.3f %7.3f %7.3f", HWT.tmpGyr.R, HWT.tmpGyr.P, HWT.tmpGyr.Y);
	printf("Ang: %7.3f %7.3f %7.3f", HWT.tmpAng.R, HWT.tmpAng.P, HWT.tmpAng.Y);
//	printf("Mag: %4.0f %4.0f %4.0f", HWT.tmpMag.X, HWT.tmpMag.Y, HWT.tmpMag.Z);
	printf("\n\n");
}

// HWTセンサ情報の取得（倒立制御）
void Get_HWT_INV(int flag)
{
	int s;
	long stamp, log, ilog;
	double roll, pitch, yaw;
	double Gyr_R, Gyr_P, Gyr_Y;
	double Acc_X, Acc_Y, Acc_Z;
	double ddO;

	if (HWT.option == 0)
		return;

	INV.oStampH = INV.nStampH;
	INV.oAng.R = INV.nAng.R;
	INV.oAng.P = INV.nAng.P;
	INV.oAng.Y = INV.nAng.Y;
	INV.oGyr.R = INV.nGyr.R;
	INV.oGyr.P = INV.nGyr.P;
	INV.oGyr.Y = INV.nGyr.Y;
	INV.oAcc.X = INV.nAcc.X;
	INV.oAcc.Y = INV.nAcc.Y;
	INV.oAcc.Z = INV.nAcc.Z;
	INV.oddO = INV.nddO;

	if (INV.option != 3)
	{
		INV.nAng.R = HWT.tmpAng.R;
		INV.nAng.P = HWT.tmpAng.P;
		INV.nAng.Y = HWT.tmpAng.Y;
		INV.nGyr.R = HWT.tmpGyr.R;
		INV.nGyr.P = HWT.tmpGyr.P;
		INV.nGyr.Y = HWT.tmpGyr.Y;
		INV.nAcc.X = HWT.tmpAcc.X;
		INV.nAcc.Y = HWT.tmpAcc.Y;
		INV.nAcc.Z = HWT.tmpAcc.Z;
		INV.nStampH = Elapsed_Time_ms(PUB.start);
		INV.nddO = (INV.nGyr.P - INV.oGyr.P) / ((INV.nStampH - INV.oStampH) * 0.001);

		if ((INV.option == 2 || INV.option == 4) && flag)
		{
			/**
			fprintf(HWT.fp,"%ld,%ld,%lf,%lf,%lf\n",
				PUB.log,HWT.nStamp,HWT.nAng.R,HWT.nAng.P,HWT.nAng.Y);
			**/
			fprintf(INV.fp, "%ld,%ld,%ld,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf\n",
					PUB.log, INV.log, INV.nStampH,
					INV.nAng.R, INV.nAng.P, INV.nAng.Y,
					INV.nGyr.R, INV.nGyr.P, INV.nGyr.Y,
					INV.nAcc.X, INV.nAcc.Y, INV.nAcc.Z,
					INV.nddO);
		}
	}
	else
	{
		if (flag)
		{
			/**
			s=fscanf(HWT.fp,"%ld,%ld,%lf,%lf,%lf\n",
				 &log,&stamp,&roll,&pitch,&yaw);
			**/
			s = fscanf(INV.fp, "%ld,%ld,%ld,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf\n",
					   &log, &ilog, &stamp, &roll, &pitch, &yaw,
					   &Gyr_R, &Gyr_P, &Gyr_Y, &Acc_X, &Acc_Y, &Acc_Z, &ddO);
			if (PUB.log != log)
				printf("INV HWT Log Error [%ld, %ld]\n", PUB.log, log);
			INV.nAng.R = roll;
			INV.nAng.P = pitch;
			INV.nAng.Y = yaw;
			INV.nGyr.R = Gyr_R;
			INV.nGyr.P = Gyr_P;
			INV.nGyr.Y = Gyr_Y;
			INV.nAcc.X = Acc_X;
			INV.nAcc.Y = Acc_Y;
			INV.nAcc.Z = Acc_Z;
			INV.nddO = ddO;
			INV.nStampH = stamp;
			// EOFのとき
			if (s == 0 || s == EOF)
			{
				PrintInfo("INV", "FILE EOF");
				PUB.state = End;
				return;
			}
		}
	}
	// ピッチ角変化分の計算
	INV.oPdO = INV.nPdO;
	INV.nPdO = Modify_Radian(INV.nAng.P - INV.oAng.P);
	Print_HWT();
}

// HWTセンサ情報の取得（地図生成，自律走行）
void Get_HWT(int flag)
{
	int s;
	long stamp, log, ilog;
	double roll, pitch, yaw;
	double Gyr_R, Gyr_P, Gyr_Y;
	double Acc_X, Acc_Y, Acc_Z;
	double ddO;

	if (HWT.option == 0)
		return;

	HWT.oStamp = HWT.nStamp;
	HWT.oAng.R = HWT.nAng.R;
	HWT.oAng.P = HWT.nAng.P;
	HWT.oAng.Y = HWT.nAng.Y;
	HWT.oGyr.R = HWT.nGyr.R;
	HWT.oGyr.P = HWT.nGyr.P;
	HWT.oGyr.Y = HWT.nGyr.Y;
	HWT.oAcc.X = HWT.nAcc.X;
	HWT.oAcc.Y = HWT.nAcc.Y;
	HWT.oAcc.Z = HWT.nAcc.Z;
	HWT.oddO = HWT.nddO;

	if (HWT.option != 3)
	{
		HWT.nAng.R = INV.nAng.R;
		HWT.nAng.P = INV.nAng.P;
		HWT.nAng.Y = INV.nAng.Y;
		HWT.nGyr.R = INV.nGyr.R;
		HWT.nGyr.P = INV.nGyr.P;
		HWT.nGyr.Y = INV.nGyr.Y;
		HWT.nAcc.X = INV.nAcc.X;
		HWT.nAcc.Y = INV.nAcc.Y;
		HWT.nAcc.Z = INV.nAcc.Z;
		HWT.nStamp = Elapsed_Time_ms(PUB.start);

		if (HWT.option == 2 && flag)
		{
			/**
			fprintf(HWT.fp,"%ld,%ld,%lf,%lf,%lf\n",
				PUB.log,HWT.nStamp,HWT.nAng.R,HWT.nAng.P,HWT.nAng.Y);
			**/
			fprintf(HWT.fp, "%ld,%ld,%ld,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf\n",
					PUB.log, INV.log, HWT.nStamp,
					HWT.nAng.R, HWT.nAng.P, HWT.nAng.Y,
					HWT.nGyr.R, HWT.nGyr.P, HWT.nGyr.Y,
					HWT.nAcc.X, HWT.nAcc.Y, HWT.nAcc.Z);
		}
	}
	else
	{
		if (flag)
		{
			/**
			s=fscanf(HWT.fp,"%ld,%ld,%lf,%lf,%lf\n",
				 &log,&stamp,&roll,&pitch,&yaw);
			**/
			s = fscanf(HWT.fp, "%ld,%ld,%ld,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf,%lf\n",
					   &log, &ilog, &stamp, &roll, &pitch, &yaw,
					   &Gyr_R, &Gyr_P, &Gyr_Y, &Acc_X, &Acc_Y, &Acc_Z);
			if (PUB.log != log)
				printf("HWT Log Error [%ld, %ld]\n", PUB.log, log);
			HWT.nAng.R = roll;
			HWT.nAng.P = pitch;
			HWT.nAng.Y = yaw;
			HWT.nGyr.R = Gyr_R;
			HWT.nGyr.P = Gyr_P;
			HWT.nGyr.Y = Gyr_Y;
			HWT.nAcc.X = Acc_X;
			HWT.nAcc.Y = Acc_Y;
			HWT.nAcc.Z = Acc_Z;
			HWT.nStamp = stamp;
			// EOFのとき
			if (s == 0 || s == EOF)
			{
				PrintInfo("HWT", "FILE EOF");
				PUB.state = End;
				return;
			}
		}
	}
	// ヨー角変化分の計算
	HWT.odO = HWT.ndO;
	HWT.ndO = Modify_Radian(HWT.nAng.Y - HWT.oAng.Y);
	Print_HWT();
}

// マルチスレッド化
void *HWT_Thread(void *arg)
{
	while (PUB.state != End)
	{
		if (Read_HWT())
			PrintError("HWT", "Error in Read_HWT!");
//		Delay_ms(20);
	}
//	Close_HWT();
	return 0;
}

// HWTの初期化
void Init_HWT(const char device[])
{
	char fname[64];
	char fname2[64];

	if (HWT.option == 0)
		return;
	if (HWT.option == 1 || HWT.option == 2)
	{
		// デバイス接続
		if ((HWT.fd = open(device, O_RDWR | O_NOCTTY)) == -1)
		{
			PrintError("HWT", "Device Connect Error!");
			exit(1);
		}
		HWT.tty.c_cflag = (B115200 | CS8 | CLOCAL | CREAD);
		HWT.tty.c_iflag = IGNPAR;
		tcflush(HWT.fd, TCIFLUSH);
		if (tcsetattr(HWT.fd, TCSANOW, &(HWT.tty)) == -1)
		{
			PrintError("HWT", "Stty Error!");
			exit(1);
		}
		// スレッド生成
		if (pthread_create(&(HWT.thread_id), NULL, HWT_Thread, (void *)NULL))
		{
			PrintError("HWT", "Pthread Create Error!");
			exit(1);
		}
		else
		{
			PrintInfo("HWT", "Start Multi-thread!");
		}
		// ログファイルの作成
		if (HWT.option == 2)
		{
			sprintf(fname, "%s%s_HWT.dat", PUB.path, PUB.Write_FileName);
			if ((HWT.fp = fopen(fname, "wb")) == NULL)
			{
				PrintError("HWT", "File Open Error!");
				exit(1);
			}
		}
		// 角度のリセットと自動キャリブレーション設定の送信
		Reset_Angle_HWT();
		Set_Calibration_Param();
	}
	else
	{
		// ログファイルの読み込み
		sprintf(fname, "%s%s_HWT.dat", PUB.path, PUB.Read_FileName);
		if ((HWT.fp = fopen(fname, "r")) == NULL)
		{
			// 見つからなかったら，BMP.FileNameで再調査
			// sprintf(fname, "%s%s_HWT.dat", PUB.path, BMP.FileName);
			// if ((HWT.fp = fopen(fname, "r")) == NULL)
			{
				PrintError("HWT", "File Open Error!");
				exit(1);
			}
		}
	}
}

// マルチスレッドの終了
void Close_HWT(void)
{
	if (HWT.option == 0)
		return;
	if (HWT.option == 1 || HWT.option == 2)
	{
		close(HWT.fd); // デバイス切断
		// スレッド終了
		pthread_detach(HWT.thread_id);
		PrintInfo("HWT", "Close Multi-thread!");
	}
	else
	{
		PrintInfo("HWT", "Close!");
	}
	// ファイルを閉じる
	if (HWT.option != 1)
		fclose(HWT.fp);
	HWT.option = 0;
}

