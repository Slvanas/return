#include "init.h"
#include "Ws.h"
#include "adc.h"
#include "pwm.h"
#include "stc15f2k60s2.h"
#include "Uart.h"
#include "qudong.h"

#include "math.h"
//加热2改为排风1，断线报警改为传感器断线报警，两路改为一路传感器
sbit hot1=P4^0;
//sbit hot2=P4^1;
sbit fan1=P4^1;
//sbit fan2=P4^3;
//sbit BAout=P5^4;
sbit CDout=P5^4;
//sbit HHAout=P4^6;
sbit loadhot1=P1^5;
//sbit loadfan1=P3^5;
sbit loadfan1=P1^6;
//sbit loadfan2=P3^7;
//
extern unsigned int xdata wddatanow;
extern unsigned int xdata pldatanow;
extern unsigned char xdata  Terrnum;
extern unsigned char xdata  Herrnum;
extern unsigned char xdata THrecok;
//
//
extern unsigned int xdata wddata2now;
extern unsigned int xdata pldata2now;
extern unsigned char xdata  Terrnum2;
extern unsigned char xdata  Herrnum2;
extern unsigned char xdata THrecok2;

extern unsigned int xdata thouttime1;
extern unsigned int xdata thouttime2;

extern unsigned int xdata wddata;
extern unsigned int xdata pldata;
extern unsigned int xdata wddata2;
extern unsigned int xdata pldata2;

extern unsigned char xdata therr1;
extern unsigned char xdata therr2;
extern unsigned int xdata handctrltime;
extern unsigned char led_status;
extern unsigned char led_status2;
extern unsigned int xdata showalltime;

unsigned char xdata led_Senbreak;
unsigned char xdata led_Senbreak2;
unsigned char xdata thhotctrl1=0;  
unsigned char xdata thsdctrl1=0;
unsigned char xdata thhotctrl2=0;
unsigned char xdata thsdctrl2=0;
unsigned char xdata thfatctrl1=0;
unsigned char xdata thfatctrl2=0;
unsigned char xdata thfathandctrl1=0;
unsigned char xdata thfathandctrl2=0;
unsigned char xdata thhothandctrl1=0;
unsigned char xdata thsdhandctrl1=0;
unsigned char xdata thhothandctrl2=0;
unsigned char xdata thsdhandctrl2=0;
unsigned char xdata th[21];

unsigned char xdata ctrl_Hot1;     

unsigned char xdata ctrl_Fan1;
unsigned char xdata ctrl_Hot2;     

unsigned char xdata ctrl_Fan2;

unsigned char xdata ctrl_break1;
unsigned char xdata ctrl_break2;
unsigned char xdata ctrl_break3;
unsigned char xdata ctrl_break4;
unsigned char xdata led_Hot1;       // connections to LCD module
unsigned char xdata led_Fan2;
unsigned char xdata led_Fan1;
unsigned char xdata led_Hot2;
unsigned char xdata led_Handhot;
unsigned char xdata led_Handfan;
unsigned char xdata led_Light;
unsigned char xdata led_Senbreak;
unsigned char xdata led_Senbreak2;
//unsigned char xdata led_Loadbreak;	
//unsigned char xdata led_Loadbreak2;	
//unsigned char xdata led_Light;
//unsigned char xdata led_Hot3;
//unsigned char xdata led_Fan3;
//unsigned char xdata led_Hotout;
//unsigned char xdata led_Sdout;
//unsigned char xdata led_Uart;
unsigned char xdata outloadnum1=0;
unsigned char xdata outloadnum2=0;
unsigned char xdata outloadnum3=0;
unsigned char xdata outloadnum4=0;

unsigned long xdata wddataall;
extern unsigned char xdata ppvv;
extern unsigned char xdata showtime;


unsigned int xdata old_wddata=0;
unsigned char xdata overflow_count1=0;

unsigned int xdata old_pldata=0;
unsigned char xdata overflow_count11=0;

unsigned int xdata old_wddata2=0;
unsigned char xdata overflow_count2=0;
unsigned int xdata old_pldata2=0;
unsigned char xdata overflow_count22=0;

extern unsigned int xdata work;

void wsdup(void)
{		   

    
    
    
	if(thouttime1>0)therr1=1;
	else therr1=0;
//	if(thouttime2>0)therr2=1;
//	else therr2=0;
	
	if(THrecok==1)
	{
		if(old_wddata == 0)
		{
			wddata=wddatanow;
			old_wddata=wddata;
		}
		else
		{
			if(abs(old_wddata-wddatanow)>=50)	//大于10摄氏度的差值，需要连续三次才能输出
			{
				overflow_count1++;
				if(overflow_count1>=5)
				{
					overflow_count1=0;
					wddata=wddatanow;
					old_wddata=wddata;
				}
			}
			else
			{
				overflow_count1=0;
				wddata=wddatanow;
				old_wddata=wddata;
			}
		}
		if(old_pldata==0)
		{
			pldata=pldatanow;
			old_pldata=pldata;
		}
		else
		{
			if(abs(old_pldata-pldatanow)>=50)	//大于10摄氏度的差值，需要连续三次才能输出
			{
				overflow_count11++;
				if(overflow_count11>=5)
				{
					overflow_count11=0;
					pldata=pldatanow;
					old_pldata=pldata;					
				}				
			}
			else
			{
				overflow_count11=0;
				pldata=pldatanow;
				old_pldata=pldata;
			}
		}
		if(pldata>1000)pldata=1000;
		THrecok=0;
	}
	//---------------------------------------------------------------------------
//	if(THrecok2==1)
//	{		
//		if(old_wddata2==0)
//		{
//			wddata2=wddata2now;
//			old_wddata2=wddata2;
//		}
//		else
//		{
//			if(abs(old_wddata2-wddata2now)>=50)
//			{
//				overflow_count2++;
//				if(overflow_count2>=5)
//				{
//					overflow_count2=0;
//					wddata2=wddata2now;
//					old_wddata2=wddata2;
//				}				
//			}
//			else
//			{
//				overflow_count2=0;
//				wddata2=wddata2now;
//				old_wddata2=wddata2;
//			}
//		}
//		if(old_pldata2==0)
//		{
//			pldata2=pldata2now;
//			old_pldata2=pldata2;
//		}
//		else
//		{
//			if(abs(old_pldata2-pldata2now)>=50)	//大于10摄氏度的差值，需要连续三次才能输出
//			{
//				overflow_count22++;
//				if(overflow_count22>=5)
//				{
//					overflow_count22=0;
//					pldata2=pldata2now;
//					old_pldata2=pldata2;
//				}				
//			}
//			else
//			{
//				overflow_count22=0;
//				pldata2=pldata2now;
//				old_pldata2=pldata2;
//			}
//		}		
//		THrecok2=0;
//		if(pldata2>1000)pldata2=1000;
//	}

	if(handctrltime==0)	
	{
        
        if(work==1)
        {
            thhotctrl1=1;
            thsdctrl1=1;	
            thfatctrl1=1;
        }
        else
        {
            thhotctrl1=0;
            thsdctrl1=0;	
            thfatctrl1=0;        
        }
//		if(therr1==1)
//		{
//			led_Senbreak=1;
//			if(wddata>1700||wddata<50)
//				{
//					thhotctrl1=0;
//				}
//				if(wddata>50)
//				{
//					if(((wddata/10)<th[2]))
//					{
//						thhotctrl1=1;				
//					}
//				}	
//				if(((wddata/10)>=th[1]))
//				{
//					thhotctrl1=0;
//				}
//				if(pldata>10)
//				{
//					if(((pldata/10)>=th[3]))
//					{
//						thsdctrl1=1;	
//					}
//				}
//				if(((pldata/10)<th[4]))
//				{
//					thsdctrl1=0;		
//				}
//				if(((wddata/10)>=th[5]))
//				{
//					thfatctrl1=1;
//				} 
//                if(((wddata/10)<th[6]))
//				{
//					thfatctrl1=0;
//				}        
//		}
//		
//	else
//		{
//			led_Senbreak=0;
//			thhotctrl1=0;
//			thsdctrl1=0;
//            thfatctrl1=0;
//		}
//		  
	
		
//		if(therr2==1)
//		{
//		led_Senbreak2=1;
//			if(wddata2>1700||wddata2<100)
//				{
//					thhotctrl2=0;
//				}
//				if(wddata2>100)
//				{
//					if(((wddata2/10)<th[8]))
//					{
//						thhotctrl2=1;
//									
//					}
//				}
//				
//				if(((wddata2/10)>=th[7]))
//				{
//					thhotctrl2=0;
//				}
//				if(pldata2>10)
//				{
//				if(((pldata2/10)>=th[9]))
//				{
//					thsdctrl2=1;
//				}
//				}
//				if(((pldata2/10)<th[10]))
//				{
//					thsdctrl2=0;
//				}													
//		}
//		else
//		{
//			led_Senbreak2=0;
//			thhotctrl2=0;
//			thsdctrl2=0;
//		}
		
	   }
}
  

void wsdcl(void)
{
		if((thhotctrl1==1)||(thsdctrl1==1))
		{
				ctrl_Hot1=1;	
		}
		else
		{			
				ctrl_Hot1=0;						
		}
        if(thfatctrl1==1)
		{
				ctrl_Fan1=1;	
		}
        else
                ctrl_Fan1=0;
        

//			if((thhotctrl2==1)||(thsdctrl2==1))
//			{				
//						ctrl_Hot2=1;	
//			}
//			else
//			{
//						ctrl_Hot2=0;									
//			}
//----------------------------------------------		
//	if(handctrltime==0)	
	if(ppvv==0)
	{		
    
            if(ctrl_Hot1==0&&loadhot1==1)
            {
                
                outloadnum1++;
                if(outloadnum1>100)
                {
                    ctrl_break1=1;
                    outloadnum1=100;	
                }
                
            }
            else
            {
                if(outloadnum1>0)outloadnum1--;
                else ctrl_break1=0;
                
            }
  
            if(ctrl_Fan1==0&&loadfan1==1)
            {
                outloadnum2++;
                if(outloadnum2>100)
                {
                    outloadnum2=100;		
                    ctrl_break2=1;
                }
            }
            else
            {
                if(outloadnum2>0)outloadnum2--;
                else ctrl_break2=0;
            }
        
	}			  

					
				  #if((xxh==4)||(xxh==5)||(xxh==6))
				  
						
//					  if(showalltime<500) 
//					  {
//					  	  if(ctrl_Hot1==1) led_status|=0x01;
//						  else  led_status&=0xFE;
//					  }
//					  else
//					  {	 
//					      if(ctrl_Hot2==1) led_status|=0x01;
//						else  led_status&=0xFE;
					  
					  if(ctrl_Hot1==1)
                      {
                          led_status|=0x01;
                          hot1=1;
                      }
                      else 
                      {
                          led_status&=0xFE;
                          hot1=0;
                      }
                      if(ctrl_Fan1==1)
                      {
                          led_status|=0x02;
                          fan1=1;
                      }
                      else
                      {
                          led_status&=0xFD;
                          fan1=0;
                      }
//                      if(ctrl_Hot2==1)hot2=1;
//						else hot2=0;
				  #endif

//------------------------------------------------------------------------------------------
				  
		if(ctrl_break1==1||ctrl_break2==1)
		{
			CDout=1;
			led_status|=0x80;
		}
		else
		{
			CDout=0;
			led_status&=0x7F;
		}
//		if(therr1==0)
//        {
//            CDout=1;
//            led_status|=0x80;
//        }     
//        else
//        {
//            CDout=0;
//            led_status&=0x7F;
//        }
		
		
		#if(tde==5)
		if(therr1==1)
		{
			PWMOUT2(pldata*(0.002*th[18])+th[17]);
			PWMOUT((wddata-100)*(0.002*th[20])+th[19]);
		}
		else
		{
			PWMOUT2(th[17]-4);
			PWMOUT(th[19]-4);
		}
		#endif     
}

