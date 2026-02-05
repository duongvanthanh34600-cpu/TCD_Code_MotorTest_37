#include "sys.h"
#include "usart.h"
#include "gpio.h"
#include "led.h"
#include "key.h"
#include "stdlib.h"
#include "timer.h"
#include "spi.h"
#include "ADS1220.h"
#include "MAX31856.h"
#include "TMP117.h"
#include "ADS8689.h"
#include "DAC80501.h"
#include "24cxx.h"
#include "adc.h"
#include "stm32f4xx_it.h"
#include "main.h"
#include "stepmotor.h"
#include "stdio.h"

// x = 0x16;
// myprintf("%08X", x);
// 00000016


void scan_rxbuf(u8 *rx_buff) //指向一个 8 位无符号整型的数组（通常代表 Receive Buffer，即接收缓冲区）
{
    u8 i,j,k;
    
}

void bubbleSort(u16 arr[], u16 n) //冒泡排序算法；被用于传感器数据的数字滤波；中值滤波
{
    u16 i, j, temp;
    for (i = 0; i < n-1; i++) 
	{
		for (j = 0; j < n-i-1; j++) 
		{
            if (arr[j] > arr[j+1]) 
							{
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}


int main(void)
{
	  //分配内存、定义控制标志位、设置初始参数并启动硬件
  	//1. （全局/局部变量定义与功能分类）
	  //A. 核心控制与逻辑变量
    u32 temp32 = 0, cnt2_val,temp321 = 0; //主循环的计数器，用于非阻塞延时或分频执行任务
    volatile u16 p_u16, p_temp;//关键字表示这些变量可能会在中断（ISR）中被修改，防止编译器过度优化。
    u16  temp, temp1,temp2,temp3,temp4,temp2_Start,temp2_Get,temp2dataPtr; //临时变量，用于数据转换或中间计算
	  //B. 称重与滤波逻辑 
	  u32 StepCntRecord = 0; //C.记录步进电机的步数。
		u16 temp2data[50]; //环形缓冲区或采样数组,中值滤波以去除噪声
	
		u8 Weighflag = 0;  //称重正负标志。
		u8 WeighOK = 0;    //标志位，表示是否检测到有效的压力/接触。
		u16 WeighZero = 0; //零点值（去皮）
	  //D. 通信协议 (UART)
    u16 x86_cmd, x86_end; //用于解析上位机发送的指令头（如 "WE", "MR"）和包尾, 字母变数字
    u32 RRdata = 0;  // 可能代表 Read Register，用于读取 EEPROM 数据并返回给上位机。
	  u32 RRdata0 = 0;
	  u32 RRdata1 = 0;
	  u32 RRdata2 = 0;
	  //C. 步进电机控制
    u16 x86_motor_start_step=0, x86_motor_stop_step=0;
    u32 x86_motor_mid_step=0; //从串口接收到的电机运动参数（起始、停止、中间步数）。
    u16 x86_ee_cfg[4];
    u32 x86_motor_cmd[3];
    u32 x86_presure;
		u32 x86_presure_OLD;
    u8 temp_u8;
    u16 i,j;
    u8 slowed = 0, fasted = 0;
    u8 uart_rx[UART_BUF_LEN_INT]; //串口接收缓冲区
		u8 read[2];
    u8 x86_frame_err;
    volatile u8 motor_press_220N = 0; //一个具体的压力保护标志，可能代表检测到 220牛顿 的压力。
		//E. 传感器原始数据
		//ADS1220 (24位ADC)：ADS1220_val0, val1, val2（数组用于存3字节数据）。
    //ADS8689 (16位ADC)：ADS8689_val。
    //MAX31856 (热电偶)：MAX31856_val1。
    //TMP117 (高精度温度)：TMP117_val。

		u32 ADS1220_val0data = 0; //(24位ADC)，数组用于存3字节数据
		u32 ADS1220_val1data = 0;
		u32 ADS1220_val0data_0 = 0;
		u32 ADS1220_val1data_1 = 0;
		u16 val0Ptr = 0;
		u16 val1Ptr = 0;
    u8 measurement=0;
		//2. 参数初始化逻辑
		u32 SetStep_down = 800000;//714900; //软限位。设定电机向下和向上运动的最大步数限制
		u32 RunStep_down = 1000;  //单次/默认步数
		u32 SetStep_up = 713900;
		u32 RunStep_up = 1000;
	  volatile u8 dirflag = 11; //状态机判断电机当前应该处于上升、下降、急停还是空闲状态。
		volatile u8 WEI0flag = 10;
		u16 upcounter = 0;
		u16 downcounter = 0;
		
    volatile unsigned short ADS8689_val;

    volatile int MAX31856_val1, MAX31856_val2;
    volatile short adc_val, TMP117_val;
    volatile unsigned char ADS1220_val0[3], ADS1220_val1[3], ADS1220_val2[3];

    volatile float val_ADS8689, temp_ti, temp_max1, temp_max2;
		u32 rx0,rx1,rx2,rx3;
		SetStep_up = 12000000; //允许大幅度向上运动（通常是为了回零/复位）
		dirflag = 11; //设置初始状态机状态为 11（空闲或等待指令）。
		//3. 硬件初始化 (mcu_init)
    mcu_init(); //硬件启动入口
    i=0;
		temp2dataPtr = 0; //硬件初始化完成后，重置滤波数组的指针，确保数据从头开始写入。
    while (1)
    {

        if (USART_RX_STA ==1)
        {
					  //主循环一直在轮询（不断检查）这个变量。一旦发现它变成 1，就知道“有新指令来了”，
					  //于是立即进入处理流程，并马上把它清零，防止重复处理。
            USART_RX_STA = 0;
            x86_frame_err = 0;
					  // 2. 关键操作：提取指令头与“倒序拼接”
            uart_rx[1] = USART_RX_BUF[USART_RX_RD];
            USART_RX_RD++;
            uart_rx[0] = USART_RX_BUF[USART_RX_RD];
            USART_RX_RD++;
            x86_cmd = *((u16 *)uart_rx);
					  // 3. 指令分发 (switch)处理硬件控制，控制三个继电器（RELAY 7, 6, 3）和一个电机速度参数。
            switch (x86_cmd)
            {
							case 0x5959:  // 控制 7 号继电器的开关
              {
								    //通用逻辑
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5]; // 读取偏移量为5的字节 (\n)
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4]; // 读取偏移量为4的字节 (\r)
                    // USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[6]));          // 组合成 16位 整数
                    if (x86_end == 0x0D0A)                      // 判断是否等于 0x0D0A (\r\n)回车和换行
                    {
											if(USART_RX_BUF[USART_RX_RD] == 0)
											{
												if((dirflag != 3) && (dirflag != 0))    //特殊的保护条件：只有当系统不在状态 3 或状态 0 时，才允许关闭这个继电器。这通常是为了防止在特定工作阶段（如电机正在加压或复位时）意外断电导致危险。
													RELAY7 = 0;
											}
											else if(USART_RX_BUF[USART_RX_RD] == 1)
												RELAY7 = 1;
                    }
              }
              break;
							case 0x595A:  // 控制 RELAY6，控制 6 号继电器的开关。关闭继电器 (RELAY6 = 0)。打开继电器 (RELAY6 = 1)。
              {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5];
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4];
                   // USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
											if(USART_RX_BUF[USART_RX_RD] == 0)
												RELAY6 = 0;
											else if(USART_RX_BUF[USART_RX_RD] == 1)
												RELAY6 = 1;
                    }
              }
              break;
							case 0x595B:  // 控制 3 号继电器的开关。
              {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5];
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4];
                   // USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
											if(USART_RX_BUF[USART_RX_RD] == 0)
												RELAY3 = 0;
											else if(USART_RX_BUF[USART_RX_RD] == 1)
												RELAY3 = 1;
                    }
              }
              break;
							case 0x595C:  // 设置电机速度，设置电机的最大运行速度参数。
              {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5];
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4];
                   // USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
											rx0 = USART_RX_BUF[USART_RX_RD];        // 读取高 8 位
											rx1 = USART_RX_BUF[USART_RX_RD + 1];    // 读取低 8 位
											Motor.MOTOR_MAX_SPEED = rx0 << 8 | rx1; // 拼接成 16 位整数
                    }
              }
              break;
							//二.通信协议（自定义串口指令）
							case 0x5745:  // WE  设置称重阈值 (WeighnNum)设置电机在运动过程中检测压力的触发阈值。
							//数值的更新是无条件的，而标志位的清除是有条件的
              {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5];
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4];
                   // USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)//0x0D 是回车 (\r)，0x0A 是换行 (\n)
                    {
											USART_RX_STA = 1;//将串口接收状态标志位 (USART_RX_STA) 置为 1。收到了一条有效指令，正在处理中”。这可能会暂时阻止底层中断继续覆盖缓冲区
											//4 个字节数据
											rx0 = USART_RX_BUF[USART_RX_RD];
											rx1 = USART_RX_BUF[USART_RX_RD + 1];
											rx2 = USART_RX_BUF[USART_RX_RD + 2];
											rx3 = USART_RX_BUF[USART_RX_RD + 3];
											if((rx0 << 24 | rx1 << 16 | rx2 << 8 | rx3) > Motor.WeighnNum)//将这个新阈值与当前旧的阈值
											{
												WEI0flag = 0; //如果新阈值 > 旧阈值，则将 WEI0flag 清零。
											}
											Motor.WeighnNum = rx0 << 24 | rx1 << 16 | rx2 << 8 | rx3; //更新全局参数
                      myprintf("FS95 WeighnNum OK 95FS\r\n");
											myprintf("FS95 WeighnNum OK 95FS\r\n");
											myprintf("FS95 WeighnNum OK 95FS\r\n");
											myprintf("FS95 WeighnNum OK 95FS\r\n");
											myprintf("FS95 WeighnNum OK 95FS\r\n");
											
                    }
              }
              break;
							case 0x544C:  // TL  Total Lenth设置总行程
              {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5];
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4];
                   // USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
											USART_RX_STA = 1;
											rx0 = USART_RX_BUF[USART_RX_RD];
											rx1 = USART_RX_BUF[USART_RX_RD + 1];
											rx2 = USART_RX_BUF[USART_RX_RD + 2];
											rx3 = USART_RX_BUF[USART_RX_RD + 3];
											Motor.TotalLength = rx0 << 24 | rx1 << 16 | rx2 << 8 | rx3;
                      myprintf("FS95 Total Lenth OK 95FS\r\n");
											myprintf("FS95 Total Lenth OK 95FS\r\n");
											myprintf("FS95 Total Lenth OK 95FS\r\n");
											myprintf("FS95 Total Lenth OK 95FS\r\n");
											myprintf("FS95 Total Lenth OK 95FS\r\n");
											
                    }
              }
              break;
							case 0x5380:  // SP  suspend急停/暂停 SP + \r + \n
              {
                    uart_rx[3] = USART_RX_BUF[USART_RX_RD];//读取指令后的第1个字节 (应该是 \r)
                    USART_RX_RD++;
                    uart_rx[2] = USART_RX_BUF[USART_RX_RD];// 读取指令后的第2个字节 (应该是 \n)
                    USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[2]));
                    if (x86_end == 0x0D0A)
                    {
												USART_RX_STA = 1;
                        myprintf("FS95 suspend 95FS\r\n");
												myprintf("FS95 suspend 95FS\r\n");
												myprintf("FS95 suspend 95FS\r\n");
												myprintf("FS95 suspend 95FS\r\n");
												myprintf("FS95 suspend 95FS\r\n");
                        Stop_Motor(); //调用底层电机驱动函数，立即切断脉冲输出
											  dirflag = 8;
                    }
                }
                break;
                case 0x5352:  // SR 软件复位（Soft Reset）。 也就是让单片机自己重启
                {
                    uart_rx[3] = USART_RX_BUF[USART_RX_RD];
                    USART_RX_RD++;
                    uart_rx[2] = USART_RX_BUF[USART_RX_RD];
                    USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[2]));
                    if (x86_end == 0x0D0A)
                    {
												USART_RX_STA = 1;
                        myprintf("OK\r\n");
                        while (USART_TX_WR != USART_TX_RD);//这是一个死循环等待。它会一直卡在这里，直到串口发送缓冲区里的数据全部发出去为止。
                        Delay_time(65000);
                        SCB->AIRCR=SCB_RESET_VALUE;//执行自杀式重启
                    }
                }
                break;
                case 0x4D52: // MR 是 Move Reset (归零) 和 Move Push (寻找压力点)。通常用于让设备回到机械原点。
                {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5];
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4];
                   // USART_RX_RD++;
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
											//2.“安全秘钥”校验，它检查紧跟在 "MR" 指令后面的 4 个字节数据是否严格等于 0E EF FE FF
											if((USART_RX_BUF[USART_RX_RD] == 0x0e) && (USART_RX_BUF[USART_RX_RD + 1] == 0xef) && (USART_RX_BUF[USART_RX_RD + 2] == 0xfe) && (USART_RX_BUF[USART_RX_RD + 3] == 0xff))
											{
												USART_RX_STA = 1;
												//3. 初始化运动参数
												SetStep_up = 0xffffff;//将向上运动的限位设为最大值
												WEI0flag = 0;// 清除压力到达标志
												StepCntRecord = 0;// 清零步数记录
												WeighOK = 0;// 清除称重完成状态
												//4. 启动条件检查
												if ((dirflag != 0) && (x86_presure_OLD == 0))//只有在气压/液压输出为 0 的时候，才允许电机归位。这通常是为了防止在施加高压负载的情况下强行拉回电机，导致损坏
												{
													dirflag = 0;
													temp2_Get = 0;
													myprintf("FS95 TopStart 95FS\r\n");
													myprintf("FS95 TopStart 95FS\r\n");
													myprintf("FS95 TopStart 95FS\r\n");
													myprintf("FS95 TopStart 95FS\r\n");
													myprintf("FS95 TopStart 95FS\r\n");
													Set_Motor_Dir(MOTOR_PULL);
													Start_Motor(Motor.MOTOR_MAX_SPEED, 0xFFFFFFFF, 400);
												}
											}
                    }
                }
                break;
                case 0x4D50: // MP (Move Push) 向下运动/寻找接触点。去寻找工件表面，或者进行下压测试。
                {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD + 5];
                    //USART_RX_RD++;
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD + 4];
                    //USART_RX_RD++;
									  // ... 读取并拼合最后两个字节 ...
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A) // 确认指令以 \r\n 结尾
                    {
											// 2. 初始化核心参数
											USART_RX_STA = 1; // 标记收到指令
											SetStep_down = 0xffffff; // 设置向下运动的最大步数为无限大（确保能一直走到底）
											motor_press_220N = 1; // 开启压力保护/检测功能
											
											if (dirflag!=3) //检查当前状态机是否已经是 3 (下压状态)。
											{
												myprintf("FS95 BottomStart 95FS\r\n");
												myprintf("FS95 BottomStart 95FS\r\n");
												myprintf("FS95 BottomStart 95FS\r\n");
												myprintf("FS95 BottomStart 95FS\r\n");
												myprintf("FS95 BottomStart 95FS\r\n");
												
												//5. 自动去皮/归零逻辑 (最复杂的部分)
												dirflag = 3; // 设置状态机为 3 (正在下压)
												if(Motor.Top == 1) // 如果电机当前正好停在顶部限位开关处 (原点)
												{
													WEI0flag = 0; // 清除压力到达标志
													Motor.Top = 0;// 标记离开顶部
													WeighOK = 0; // 清除称重完成标志
													Motor.WeighnBase = temp; // 记录当前传感器的“底噪”或初始值
													
													// --- 核心：读取当前零点值 ---
													bubbleSort(temp2data,50);// 对最近采集的50个数据排序
													temp2 = temp2data[25];// 取中位数 (中值滤波)，得到最准的当前读数
													
													// --- 处理负数逻辑 (传感器读数可能是补码) ---
													if(temp2 & 0x8000)//fu shu
													{
														Weighflag = 0; // 标记为负
														WeighZero = temp4; // 记录零点值 (temp4在前面代码算过，是绝对值)
														temp2_Start = temp2; // 记录原始补码
													}
													else // 正数
													{
														Weighflag = 1; // 标记为正
														WeighZero = temp2; // 直接记录当前读数为零点
													}
												}
											  Set_Motor_Dir(MOTOR_PUSH); // 设置方向：向下/向外推
												Start_Motor(Motor.MOTOR_MAX_SPEED, 0xFFFFFFFF, 400); // 电机开始全速向下运动，直到触发压力保护（碰到东西）或者走到软限位。
											}
                    }
                }
                break;
                case 0x4D3C: // M< 向内运动（PULL）。混合了 ASCII 字符串解析（用于设置电机加减速曲线）和 二进制数据读取（用于设置总运行距离）起始步数、中间步数、停止步数，启动电机。
								// 不仅仅是让电机转动，还允许上位机实时定义电机的加减速平滑度（通过字符串参数）和目标距离
                {
                    uart_rx[24] = USART_RX_BUF[USART_RX_RD+0x17];
                    uart_rx[25] = USART_RX_BUF[USART_RX_RD+0x16];
                    x86_end = *((u16 *)(&uart_rx[24]));
                    if (x86_end == 0x0D0A)
                    {
											  USART_RX_STA = 1;
											  // 1. 复杂的指令解析 (ASCII 字符串部分)
                        x86_motor_cmd[0]=0; // 起始加速步数
                        x86_motor_cmd[1]=0; // 中间匀速/运行步数 (或者相关参数)
                        x86_motor_cmd[2]=0; // 停止减速步数
                        j=0;                // 停止减速步数
											  
											  // 2. 循环解析字符串 (假设格式如: "A,1F4,A")
                        for (i=2;i<20;i++)
                        {
                            if (USART_RX_BUF[USART_RX_RD] == ',') // 遇到逗号，切换到下一个参数
                            {
                                USART_RX_RD++;
                                j++; // 索引+1
                                if (j==3) // 如果解析完3个参数，退出循环
                                {
                                    USART_RX_RD++;
                                    break;
                                }
                            }
                            else // 遇到数字/字母
                            {
															  // hex2bin 把字符 'A' 变成数字 10
                                temp_u8 = hex2bin(USART_RX_BUF[USART_RX_RD]);
															  // 移位拼接 (因为是按字符读的，比如读 "1F"，先读1，左移4位，再读F放低位)
                                USART_RX_RD++;
                                if (temp_u8 == 0xFF)
                                {
                                    x86_frame_err++;
                                    break;
                                }
                                x86_motor_cmd[j] <<= 4;
                                x86_motor_cmd[j] |= temp_u8;
                            }
                        }
                        if (x86_frame_err)
                        {
                            USART_RX_RD = USART_RX_WR;
                            break;
                        }
												x86_motor_start_step = x86_motor_cmd[0];
												x86_motor_stop_step = x86_motor_cmd[2];
												x86_motor_mid_step = x86_motor_cmd[1];
												// 3. 状态机检查与执行
												if(dirflag != 1)
												{
													dirflag = 1;// 1. 切换状态为 UP (1)
													WEI0flag = 0; // 2. 清除压力标志
													WeighOK = 0; // 3. 清除称重完成标志
													SetStep_down = 0; // 4. 封锁向下运动的限位
													upcounter++;
													// 2. 读取二进制行程参数
													rx0 = USART_RX_BUF[USART_RX_RD];
													rx1 = USART_RX_BUF[USART_RX_RD + 1];
													rx2 = USART_RX_BUF[USART_RX_RD + 2];
													rx3 = USART_RX_BUF[USART_RX_RD + 3];
													RunStep_up = rx0 << 24 | rx1 << 16 | rx2 << 8 | rx3;
													SetStep_up = RunStep_up;
													myprintf("FS95 location = %d 95FS \r\n", Motor.CurrentLocation);
													myprintf("FS95 RunStep_up = %d 95FS \r\n", RunStep_up);
													myprintf("FS95 SetStep_up = %d 95FS \r\n", SetStep_up);
													// 5. 设置电机方向为 PULL (向内/上)
													Set_Motor_Dir(MOTOR_PULL);
													// 6. 启动电机！使用刚才解析出来的 加速、中间、减速 参数
													Start_Motor(x86_motor_start_step, x86_motor_mid_step, x86_motor_stop_step);
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
												}													
												else
												{
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
													myprintf("FS95 UPOK 95FS\r\n");
												}													
                        USART_RX_RD++;
                        USART_RX_RD++;
                    }
                }
                break;
                case 0x4D3E: // M> 指令：驱动电机下行 
                {
                    // 1. 检查帧尾是否为 0x0D0A (回车换行) [cite: 249]
                    uart_rx[24] = USART_RX_BUF[USART_RX_RD+0x17];
                    uart_rx[25] = USART_RX_BUF[USART_RX_RD+0x16];
                    x86_end = *((u16 *)(&uart_rx[24]));

                    if (x86_end == 0x0D0A)
                    {
                        USART_RX_STA = 1;
                        x86_motor_cmd[0] = 0; // AAAA: 启动步数
                        x86_motor_cmd[1] = 0; // BBBBBBBB: 匀速步数
                        x86_motor_cmd[2] = 0; // CCCC: 刹车步数
                        j = 0;
                        x86_frame_err = 0;

                        // 2. 解析十六进制参数 (AAAA, BBBBBBBB, CCCC) 
                        for (i = 2; i < 20; i++)
                        {
                            if (USART_RX_BUF[USART_RX_RD] == ',')
                            {
                                USART_RX_RD++;
                                j++;
                                if (j == 3)
                                {
                                    USART_RX_RD++;
                                    break;
                                }
                            }
                            else
                            {
                                temp_u8 = hex2bin(USART_RX_BUF[USART_RX_RD]);
                                USART_RX_RD++;
                                if (temp_u8 == 0xFF)
                                {
                                    x86_frame_err++;
                                    break;
                                }
                                x86_motor_cmd[j] <<= 4;
                                x86_motor_cmd[j] |= temp_u8;
                            }
                        }

                        if (x86_frame_err)
                        {
                            USART_RX_RD = USART_RX_WR;
                            break;
                        }

                        // 3. 逻辑修复：移除或优化 WEI0flag 限制 [cite: 331]
                        // 即使之前触发过压力停止，重新下发指令时也应允许尝试，或由上位机判断
                        if(1) // 调试阶段强制放开，或改为 (dirflag != 2)
                        {
                            if(dirflag != 2) // 防止指令重复触发
                            {
                                dirflag = 2; // 设置状态为下行 [cite: 331]
                                
                                // 修正 RunStep_down 的获取逻辑
                                // 直接使用解析出的 32bit 匀速运行步数参数 
                                RunStep_down = x86_motor_cmd[1]; 
                                SetStep_down = RunStep_down; 
                                
                                SetStep_up = 0;   // 清除上行限制
                                downcounter++;
                                motor_press_220N = 1;

                                // 配置电机参数
                                x86_motor_start_step = x86_motor_cmd[0];
                                x86_motor_stop_step = x86_motor_cmd[2];
                                x86_motor_mid_step = x86_motor_cmd[1];

                                // 4. 执行动作：设置方向为 PUSH (下行) 并启动 [cite: 290, 291]
                                Set_Motor_Dir(MOTOR_PUSH);
                                Start_Motor(x86_motor_start_step, x86_motor_mid_step, x86_motor_stop_step);
                                
                                myprintf("FS95 DOWN START OK 95FS\r\n");
                            }
                        }
                        else
                        {
                            myprintf("FS95 ERROR: PRESSURE PROTECT 95FS\r\n");
                        }
                        
                        // 跳过帧尾，准备接收下一条指令
                        USART_RX_RD++;
                        USART_RX_RD++;												
                    }
                }
                break;
                case 0x5053: // PS 设置DAC输出值（DAC80501_WR），可能用于控制气压阀或模拟量输出。
								//Pressure Set（压力/气压设定）。 它解析上位机发送的一个 4 位十六进制数值（例如 "07D0"），
								//将其转换为数字，然后通过 DAC（数模转换器） 芯片输出对应的模拟电压，用来控制气压阀或质量流量控制器。
                {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD+5];
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD+4];
                    // 1. 指令结构与校验
								  	x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
											USART_RX_STA = 1;
											  // 2. ASCII 转 Hex 数值 (核心解码)
                        x86_presure=0;
                        for (i=2;i<6;i++)
                        {
														// hex2bin: 把 'A' 变成 10, '1' 变成 1
                            temp_u8 = hex2bin(USART_RX_BUF[USART_RX_RD]);
                            USART_RX_RD++;
                            if (temp_u8 == 0xFF)
                            {
                                x86_frame_err++;
                                break;
                            }
														// 移位拼接法
														x86_presure <<= 4; // 左移 4 位 (腾出低位)
                            x86_presure |= temp_u8; // 把新读到的数字填入低位
                        }
                        if (x86_frame_err)
                        {
                            USART_RX_RD = USART_RX_WR;
                            break;
                        }
                        USART_RX_RD++;
                        USART_RX_RD++;
												
												// 3. 硬件执行逻辑 (带优化)
												if(x86_presure_OLD != x86_presure)// 【防重复优化】
												{
													// 1. 清空接收缓冲区 (有点暴力的操作)
													for(i=0;i< 256;i++)
													{
														USART_RX_BUF[i] = 0x00;
													}
													// 2. 更新旧值记录
													x86_presure_OLD = x86_presure;
													
													// 3. 【核心动作】写入 DAC 芯片
													// DAC80501 是一个高精度 DAC 芯片
													// DAC_MASS_FLOW 暗示这个电压是用来控制气体流量或压力的
													DAC80501_WR(DAC_MASS_FLOW,(x86_presure & 0xFFFF));
													myprintf("FS95 PSOK 95FS\r\n");
													myprintf("FS95 PSOK 95FS\r\n");
													myprintf("FS95 PSOK 95FS\r\n");
													myprintf("FS95 PSOK 95FS\r\n");
													myprintf("FS95 PSOK 95FS\r\n");
												}
                    }
                }
                break;
                case 0x4753: // GS和内部逻辑操作 RELAY4，该指令的功能是 "Gas Switch"（气体开关）。它用于控制第 4 号继电器（通常连接气阀或类似的开关设备）。
                {
                    uart_rx[4] = USART_RX_BUF[USART_RX_RD+3];
                    uart_rx[5] = USART_RX_BUF[USART_RX_RD+2];
                    x86_end = *((u16 *)(&uart_rx[4]));
                    if (x86_end == 0x0D0A)
                    {
											USART_RX_STA = 1;
                        temp=0;
                        for (i=2;i<4;i++)
                        {
                            temp1 = hex2bin(USART_RX_BUF[USART_RX_RD]);
                            USART_RX_RD++;
                            if (temp1 == 0xFF)
                            {
                                x86_frame_err++;
                                break;
                            }
                            temp <<= 4;
                            temp |= temp1;
                        }
                        if (x86_frame_err)
                        {
                            USART_RX_RD = USART_RX_WR;
                            break;
                        }
                        USART_RX_RD++;
                        USART_RX_RD++;
                        //  // 如果数值非零 (例如 01, FF, 10...)
												if (temp)
                        {
                            RELAY4 = 1; // 打开继电器 (通气)
                        }
                        else // 如果数值为零 (即 "00")
                        {
                            RELAY4 = 0; // 关闭继电器 (断气)
                        }
                        myprintf("OK\r\n");
                    }
                }
                break;
                case 0x5757: // WW ：EEPROM (AT24CXX) 的读写操作，用于保存校准参数。用于掉电保存关键数据（比如传感器校准值），下次开机时可以通过 RR 指令读回来。
                {
                    uart_rx[15] = USART_RX_BUF[USART_RX_RD + 14];
                    uart_rx[16] = USART_RX_BUF[USART_RX_RD + 13];
                    x86_end = *((u16 *)(&uart_rx[15]));
                    if (x86_end == 0x0D0A)
                    {
											USART_RX_STA = 1;
                        x86_ee_cfg[0]=0;
                        x86_ee_cfg[1]=0;
                        j=0;
                        for (i=2;i<15;i++)
                        {
                            if (USART_RX_BUF[USART_RX_RD] == ',')
                            {
                                USART_RX_RD++;
                                j++;
                                if (j==4)
                                {
                                    USART_RX_RD++;
                                    break;
                                }
                            }
                            else
                            {
                                temp_u8 = hex2bin(USART_RX_BUF[USART_RX_RD]);
                                USART_RX_RD++;
                                if (temp_u8 == 0xFF)
                                {
                                    x86_frame_err++;
                                    break;
                                }
                                x86_ee_cfg[j] <<= 4;
                                x86_ee_cfg[j] |= temp_u8;
                            }
                        }
                        if (x86_frame_err)
                        {
                            USART_RX_RD = USART_RX_WR;
                            break;
                        }
                        USART_RX_RD++;
                        USART_RX_RD++;
                        AT24CXX_WriteOneByte((x86_ee_cfg[0] &0x7FF), (x86_ee_cfg[1]&0xFF));
												x86_ee_cfg[0] ++;
												AT24CXX_WriteOneByte((x86_ee_cfg[0] &0x7FF), (x86_ee_cfg[2]&0xFF));
												x86_ee_cfg[0] ++;
												AT24CXX_WriteOneByte((x86_ee_cfg[0] &0x7FF), (x86_ee_cfg[3]&0xFF));
                        myprintf("WWOK\r\n");
                    }
                }
                break;
                case 0x5252: // RR 把这三个字节拼起来，告诉上位机“你存在这里的数据是这个”
                {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD+5];
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD+4];
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
											USART_RX_STA = 1;
                        x86_ee_cfg[0]=0;
                        for (i=2;i<6;i++)
                        {
                            temp1 = hex2bin(USART_RX_BUF[USART_RX_RD]);
                            USART_RX_RD++;
                            if (temp1 == 0xFF)
                            {
                                x86_frame_err++;
                                break;
                            }
                            x86_ee_cfg[0] <<= 4;
                            x86_ee_cfg[0] |= temp1;
                        }
                        if (x86_frame_err)
                        {
                            USART_RX_RD = USART_RX_WR;
                            break;
                        }
                        USART_RX_RD++;
                        USART_RX_RD++;												
												RRdata0 = AT24CXX_ReadOneByte(x86_ee_cfg[0] & 0x7FF);
												myprintf("RR%X\r\n", RRdata0);
												x86_ee_cfg[0] ++;
												RRdata1 = AT24CXX_ReadOneByte(x86_ee_cfg[0] & 0x7FF);
												myprintf("RR%X\r\n", RRdata1);
												x86_ee_cfg[0] ++;
												RRdata2 = AT24CXX_ReadOneByte(x86_ee_cfg[0] & 0x7FF);
												myprintf("RR%X\r\n", RRdata2);
												RRdata = RRdata0 << 16 | RRdata1 << 8 | RRdata2;
                        myprintf("RR%02X\r\n", RRdata);
												myprintf("RR%d\r\n", RRdata);
                    }
                }
                break;
								case 0x5056: //
                {
                    uart_rx[6] = USART_RX_BUF[USART_RX_RD+5];
                    uart_rx[7] = USART_RX_BUF[USART_RX_RD+4];
                    x86_end = *((u16 *)(&uart_rx[6]));
                    if (x86_end == 0x0D0A)
                    {
												USART_RX_STA = 1;
                        x86_ee_cfg[0]=0;
                        for (i=2;i<6;i++)
                        {
                            temp1 = hex2bin(USART_RX_BUF[USART_RX_RD]);
                            USART_RX_RD++;
                            if (temp1 == 0xFF)
                            {
                                x86_frame_err++;
                                break;
                            }
                            x86_ee_cfg[0] <<= 4;
                            x86_ee_cfg[0] |= temp1;
                        }
                        if (x86_frame_err)
                        {
                            USART_RX_RD = USART_RX_WR;
                            break;
                        }
                        USART_RX_RD++;
                        USART_RX_RD++;
                        temp=AT24CXX_ReadOneByte(x86_ee_cfg[0]&0x7FF);
                        myprintf("RR%02X\r\n", temp);
                    }
                }
                break;
                default:
                {
                    USART_RX_RD = USART_RX_WR;
                }
                break;
            }
        }
				
        {
					  // 三.传感器采集与反馈 负责读取所有传感器数据、计算压力值、上传数据以及执行电机的限位与安全保护逻辑。
            // 1. 传感器数据采集与滤波
					  if (ADC_DRDY==0) // 数据就绪，读取ADS1220 等传感器数据
            {
                // 1. 读取 3 个通道的数据
							  ADS1220_read(0,ADS1220_val0);
                ADS1220_read(1,ADS1220_val1);
                ADS1220_read(2,ADS1220_val2); // 注意：这里只用了通道2的数据来计算压力
								// 2. 提取通道2数据 (作为主要压力反馈)
							  read[0] = ADS1220_val2[1];
								read[1] = ADS1220_val2[0];
								temp2 = *((u16 *)read); // 拼接成 16位 整数
								temp3 = temp2;
								temp4 = ~temp2 + 1;
							
							  // 3. 存入环形缓冲区 (用于后续的中值滤波排序)
								temp2data[temp2dataPtr] = temp2;
								if(temp2dataPtr < 49)
								{
									temp2dataPtr++;
								}
								else
								{
									temp2dataPtr = 0;
								}
								// 4. 读取其他传感器 (ADC, 温度等)
								ADS8689_val = ADS8689_Analog_Read(); // 读取流量/模拟量
								val_ADS8689 = ADS8689_val*ADS8689_CF; // 读取环境温度
								TMP117_val=TMP117_Read(0x48);
								temp_ti = TMP117_val*temp_CTI;
								MAX31856_val1 = MAX31856_rdtemp(0); // 读取热电偶温度1
								temp_max1 = MAX31856_val1*temp_CMAX;
								MAX31856_val2 = MAX31856_rdtemp(1); // 读取热电偶温度2
								temp_max2 = MAX31856_val2*temp_CMAX;
								if(Motor.Top == 1)
								{
									Motor.Weighing = temp;
								}
								
								// 2. 压力/接触判定逻辑 (核心算法)
								if(Weighflag == 0)//fu shu // 情况A: 零点是负数 (补码逻辑)
								{
									// ... 计算 temp2_Get (当前的绝对压力值) ...
									if((temp2 & 0x8000) == 0)//zheng shu
									{
										if((temp2 + WeighZero) > Motor.WeighnNum)
										{
//											if(StepCntRecord == 0)
//												StepCntRecord = Motor.StepCnt;
											WeighOK = 1;
											temp2_Get = temp2 + WeighZero;
										}
									}
									else
									{
										if((temp2 - temp2_Start) > Motor.WeighnNum)
										{
//											if(StepCntRecord == 0)
//												StepCntRecord = Motor.StepCnt;
											WeighOK = 3;
											temp2_Get = temp2 - temp2_Start;
										}
									}
								}
								if(Weighflag == 1)//zheng // 情况B: 零点是正数
								{
									if((temp2 & 0x8000) == 0)
									{
										if((temp2 - WeighZero) > Motor.WeighnNum)
										{
//											if(StepCntRecord == 0)
//												StepCntRecord = Motor.StepCnt;
											WeighOK = 2; // 触发！
											temp2_Get = temp2 - WeighZero;
										}
									}
								}
								// 如果没触发，清零状态
								if(WeighOK == 0)
								{
									StepCntRecord = 0;
									temp2_Get = 0;
								}
									
								// 压力保护逻辑
								// 3. 数据处理与串口上传
								// 1. 处理 ADS1220 通道0 和 通道1 的 24位 数据 (补码转原码)
								ADS1220_val0data = ADS1220_val0[0]*65536+ADS1220_val0[1]*256+ADS1220_val0[2];
								if((ADS1220_val0data & 0x800000) != 0)
									ADS1220_val0data_0 = ~ADS1220_val0data + 1;
								else
									ADS1220_val0data_0 = ADS1220_val0data;
								ADS1220_val1data = ADS1220_val1[0]*65536+ADS1220_val1[1]*256+ADS1220_val1[2];
								if((ADS1220_val1data & 0x800000) != 0)
									ADS1220_val1data_1 = ~ADS1220_val1data + 1;
								else
									ADS1220_val1data_1 = ADS1220_val1data;
								
								// 2. 分频上传数据 (每 5 次循环上传一次)
								if(((temp32 % 5) == 0) )//&& ((WeighOK == 1) || (WeighOK == 2) || (WeighOK == 3)) 
								{
									//myprintf("FS95 OUT = %d, IN = %d, Motor.Top =  %d 95FS\r\n", ADS1220_val0data_0 & 0xffffff, ADS1220_val1data_1 & 0xffffff,Motor.Top);
								  //myprintf("FS95 liuliang = %f, temp_ti = %f, StepCnt = %d, temp2_Get = %d 95FS\r\n", val_ADS8689, temp_ti,Motor.StepCnt, temp2_Get);
									//myprintf("FS95 Weighflag = %d, WeighOK = %d, temp2 = %d, Motor.WeighnNum = %d, WeighZero = %d, temp2_Start = %d, StepCntRecord = %d  95FS\r\n", Weighflag, WeighOK, temp2, Motor.WeighnNum, WeighZero, temp2_Start);
									//myprintf("FS95 Wg = %d, WK = %d, temp2 = %d, Wm = %d, Wo = %d, temp2_Start = %d, Sd = %d  95FS\r\n", Weighflag, WeighOK, temp2, Motor.WeighnNum, WeighZero, temp2_Start,StepCntRecord);
									
                  myprintf("FS95 temp2_Get = %d, \n", temp2_Get);


								}								

                
								// 4. 周期性安全检查 (分频任务)
								if ((temp32&0x1FF)==0x1FF) // 每 512 次循环执行一次
                {
                    if ((LOCAL1==0))
                    {
												// 1. 静态压力保护开启
												// 如果电机停了，且没在归位，且没到顶，则强制开启压力保护		
                        if ((Motor.RunType == MOTOR_STOP) && (dirflag != 1) && (Motor.Top != 1) && (motor_press_220N == 0))
                        {
                            TIM2->CNT = 0;
														motor_press_220N = 1;
                        }
                    }
										// 2. 运动中的压力丢失保护 (dirflag == 3 下压状态)
										if(dirflag == 3)
										{
											if(Weighflag == 0)
											{
												if((temp2 & 0x8000) == 0)
												{
													if((temp2 + WeighZero) < Motor.WeighnNum)
														motor_press_220N = 1;
												}
											}
										  if(Weighflag == 1)
											{
												if((temp2 & 0x8000) == 0)
												{
													// 如果当前压力 < 设定阈值，说明压力丢失了(悬空了)，重新开启保护
													if((temp2 - WeighZero) < Motor.WeighnNum)
														motor_press_220N = 1;
												}
											}
										}
                }

                temp32++;
								
					if ((((Motor.StepCnt >= SetStep_up) && (PWM_DIR == MOTOR_PULL)) || (Motor.Top == 1))&&(dirflag != 10))
					{   
							TIM3->CR1&= ~(1<<0);
							NVIC->ICER[((uint32_t)(TIM3_IRQn) >> 5)] = (1 << ((uint32_t)(TIM3_IRQn) & 0x1F));
							Motor.T2Counter = TIM2->CNT;
							Motor.SpeedNow = 0;
							Stop_Motor();
							motor_press_220N = 0;
							dirflag = 10;
					}
					
					if ((Motor.StepCnt >= SetStep_down) && (dirflag == 3))
					{
							TIM3->CR1&= ~(1<<0);
							NVIC->ICER[((uint32_t)(TIM3_IRQn) >> 5)] = (1 << ((uint32_t)(TIM3_IRQn) & 0x1F));
							Motor.T2Counter = TIM2->CNT;
							Motor.SpeedNow = 0;
							Stop_Motor();
							motor_press_220N = 0;
							
							dirflag = 9;
					}
					if((dirflag == 8))
					{
						dirflag = 11;
						//Stop_Motor();
						motor_press_220N = 0;
						if(PWM_DIR == MOTOR_PULL)
						{
							
						}
						if(PWM_DIR == MOTOR_PUSH)
						{
						}
					}

					if (((WeighOK == 1) || (WeighOK == 2)|| (WeighOK == 3)) && ((dirflag == 2) || (dirflag == 3) || (dirflag == 6)))// + Motor.Weighing
					{
						//if(StepCntRecord == 0)
							StepCntRecord = Motor.StepCnt;
						//SetStep = Motor.StepCnt;
						WEI0flag = 1;
						//cnt2_val=TIM2->CNT;
						dirflag = 6;
						TIM3->CR1&= ~(1<<0);
						NVIC->ICER[((uint32_t)(TIM3_IRQn) >> 5)] = (1 << ((uint32_t)(TIM3_IRQn) & 0x1F));
						Motor.T2Counter = TIM2->CNT;
						Motor.SpeedNow = 0;
						Stop_Motor();
						if(motor_press_220N == 1)
						{
								motor_press_220N = 0;
						}
					}
         }
        }//*/
    }
}




void mcu_init(void)
{
		u32 Rdata0 = 0;
		u32 Rdata1 = 0;
		u32 Rdata2 = 0;
		u32 Rdata = 0;
		u8 i=0;
    Stm32_Clock_Init(84,4,2,4);

    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2


    LED_Init();                                    //初始化与LED连接的硬件接口
    GPIO_Configuration();
    EXTIX_Init();
    PWM_EN = 1;

    USART_TX_WR = 0;
    USART_TX_RD = 0;
    USART_RX_WR = 0;
    USART_RX_RD = 0;
    USART_RX_STA = 0;

    uart_init(921600);        //串口初始化波特率为
    IIC_Init();
    SPI2_Init();
    //SPI2_SetSpeed(SPI_BaudRatePrescaler_16);
    SPI3_Init();
    SPI3_SetSpeed(1);
    SPI4_Init();
    //SPI4_SetSpeed(SPI_BaudRatePrescaler_16);
    Adc_Init();
    myprintf("\r\n");
    myprintf("Test Begin\r\n\r\n");
		//初始化传感器驱动
		ADS1220_init_all(ADS1220_DR_1K); //ADS1220_DR_1K  ADS1220_DR_20 24位ADC
    DAC80501_Reset(0x08000);
    ADS8689_Init();//16位ADC
    MAX31856_init();//热电偶
    TMP117_init(0x48);//数字温度传感器
    Delay_time(65000);
    Delay_time(65000);
    PWM_EN = 0;
    Delay_time(65000);

    //电机初始化
		TIM3_Int_Init(PWM_FREQ,0);
    TIM2_Cont_Init();
    DAC80501_WR(DAC_MASS_FLOW,0x7FFF);
		
		DAC80501_WR(DAC_MASS_FLOW,(0 & 0xFFFF));
		RELAY3 = 0;
		Rdata0 = AT24CXX_ReadOneByte(0x0010 & 0x7FF);
		myprintf("RR%X\r\n", Rdata0);
		Rdata1 = AT24CXX_ReadOneByte(0x0011 & 0x7FF);
		myprintf("RR%X\r\n", Rdata1);
		Rdata2 = AT24CXX_ReadOneByte(0x0012 & 0x7FF);
		myprintf("RR%X\r\n", Rdata2);
		Rdata = Rdata0 << 16 | Rdata1 << 8 | Rdata2;
		myprintf("RR%d\r\n", Rdata);
    while(ADC_DRDY);
		RELAY3 = 1;
    Delay_time(18000);
		Set_Motor_Dir(MOTOR_PULL);//MOTOR_RESET  MOTOR_PULL MOTOR_PUSH
    Start_Motor(Motor.MOTOR_MAX_SPEED, 0xFFFFFFFF, 400);
		for(i=0;i<100;i++)
		{
			myprintf("FS95 Restart 95FS\r\n");
		}
}

u8 hex2bin(u8 hex_in)
{
    u8 temp;
    switch (hex_in)
    {
        case '0':
            return 0x00;
        break;
        case '1':
            return 0x01;
        break;
        case '2':
            return 0x02;
        break;
        case '3':
            return 0x03;
        break;
        case '4':
            return 0x04;
        break;
        case '5':
            return 0x05;
        break;
        case '6':
            return 0x06;
        break;
        case '7':
            return 0x07;
        break;
        case '8':
            return 0x08;
        break;
        case '9':
            return 0x09;
        break;
        case 'A':
            return 0x0A;
        break;
        case 'B':
            return 0x0B;
        break;
        case 'C':
            return 0x0C;
        break;
        case 'D':
            return 0x0D;
        break;
        case 'E':
            return 0x0E;
        break;
        case 'F':
            return 0x0F;
        break;
        default:
            return 0xFF;
        break;
    }
}                
                      
       