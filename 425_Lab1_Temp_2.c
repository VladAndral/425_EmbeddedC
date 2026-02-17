// ***************************************************************************************
// 1.0 - Heading
// Name:   		LedBlink.c		- will be renamed yea baby
// Rewritten by Vladimir Andral and David DeBruler
// Replaced with L21QC: read switches, ADC, drive DAC & filters, keyboard,   DONE
// ***************************************************************************************

// 2.0 - Declarations
//#include "TM4C123GH6PM.h"	// Header file accesses registers in TMC123 microcontroller
													// this compiler ignores the #include statement.  don't know why yet

// 2.1 - Master Port Clock
#define SYSCTL_RCGC2_R          (*((volatile unsigned long *)0x400FE108))


// Note: The port definitions are macros.
// Everywhere in the code, the compiler is replacing the macro.
// ie: "GPIO_PORTF_DATA_R" is replaced with the memory address on the right, "0x400253FC".
// This is just meant to make it more readable.

// 2.2 - GPIO Port F
#define GPIO_PORTF_DATA_R       (*((volatile unsigned long *)0x400253FC))
#define GPIO_PORTF_DIR_R        (*((volatile unsigned long *)0x40025400))
#define GPIO_PORTF_AFSEL_R      (*((volatile unsigned long *)0x40025420))
#define GPIO_PORTF_PUR_R        (*((volatile unsigned long *)0x40025510))
#define GPIO_PORTF_DEN_R        (*((volatile unsigned long *)0x4002551C))
#define GPIO_PORTF_LOCK_R       (*((volatile unsigned long *)0x40025520))
#define GPIO_PORTF_CR_R         (*((volatile unsigned long *)0x40025524))
#define GPIO_PORTF_AMSEL_R      (*((volatile unsigned long *)0x40025528))
#define GPIO_PORTF_PCTL_R       (*((volatile unsigned long *)0x4002552C))

// 2.3 - NVIC = Systick
#define NVIC_ST_RELOAD_R		(*((volatile unsigned long *)0xE000E014))
#define NVIC_ST_CTRL_R			(*((volatile unsigned long *)0xE000E010))

// 2.4 - GPIO Port E					
#define GPIO_PORTE_DATA_R       (*((volatile unsigned long *)0x400243FC))
#define GPIO_PORTE_DIR_R        (*((volatile unsigned long *)0x40024400))
#define GPIO_PORTE_AFSEL_R      (*((volatile unsigned long *)0x40024420))
#define GPIO_PORTE_PUR_R        (*((volatile unsigned long *)0x40024510))
#define GPIO_PORTE_DEN_R        (*((volatile unsigned long *)0x4002451C))
#define GPIO_PORTE_CR_R         (*((volatile unsigned long *)0x40024524))
#define GPIO_PORTE_AMSEL_R      (*((volatile unsigned long *)0x40024528))
#define GPIO_PORTE_PCTL_R       (*((volatile unsigned long *)0x4002452C))

// 2.5 - ADC AIN0 (PE3)					
#define SYSCTL_RCGCADC_R		(*((volatile unsigned long *)0x400FE638))
#define ADC0_ACTSS_R			(*((volatile unsigned long *)0x40038000))
#define ADC0_EMUX_R				(*((volatile unsigned long *)0x40038014))
#define ADC0_SSMUX3_R			(*((volatile unsigned long *)0x400380A0))
#define ADC0_SSCTL3_R			(*((volatile unsigned long *)0x400380A4))
#define ADC0_PSSI_R				(*((volatile unsigned long *)0x40038028))
#define ADC0_SSFIFO3_R			(*((volatile unsigned long *)0x400380A8))
#define ADC0_IM_R				(*((volatile unsigned long *)0x40038008))	
#define ADC0_ISC_R				(*((volatile unsigned long *)0x4003800C))	
#define ADC0_RIS_R				(*((volatile unsigned long *)0x40038004))	
#define ADC0_SSPRI_R			(*((volatile unsigned long *)0x40038020))

// 2.6 - GPIO Port D					
#define GPIO_PORTD_DATA_R       (*((volatile unsigned long *)0x400073FC))
#define GPIO_PORTD_DIR_R        (*((volatile unsigned long *)0x40007400))
#define GPIO_PORTD_AFSEL_R      (*((volatile unsigned long *)0x40007420))
#define GPIO_PORTD_PUR_R        (*((volatile unsigned long *)0x40007510))
#define GPIO_PORTD_DEN_R        (*((volatile unsigned long *)0x4000751C))
#define GPIO_PORTD_CR_R         (*((volatile unsigned long *)0x40007524))
#define GPIO_PORTD_AMSEL_R      (*((volatile unsigned long *)0x40007528))

// 2.7 - GPIO Port C					
#define GPIO_PORTC_DATA_R       (*((volatile unsigned long *)0x400063FC))
#define GPIO_PORTC_DIR_R        (*((volatile unsigned long *)0x40006400))
#define GPIO_PORTC_AFSEL_R      (*((volatile unsigned long *)0x40006420))
#define GPIO_PORTC_PUR_R        (*((volatile unsigned long *)0x40006510))
#define GPIO_PORTC_DEN_R        (*((volatile unsigned long *)0x4000651C))
#define GPIO_PORTC_CR_R         (*((volatile unsigned long *)0x40006524))
#define GPIO_PORTC_AMSEL_R      (*((volatile unsigned long *)0x40006528))

// 2.8 - GPIO Port B					
#define GPIO_PORTB_DATA_R       (*((volatile unsigned long *)0x400053FC))
#define GPIO_PORTB_DIR_R        (*((volatile unsigned long *)0x40005400))
#define GPIO_PORTB_AFSEL_R      (*((volatile unsigned long *)0x40005420))
#define GPIO_PORTB_PUR_R        (*((volatile unsigned long *)0x40005510))
#define GPIO_PORTB_DEN_R        (*((volatile unsigned long *)0x4000551C))
#define GPIO_PORTB_CR_R         (*((volatile unsigned long *)0x40005524))
#define GPIO_PORTB_AMSEL_R      (*((volatile unsigned long *)0x40005528))	

//  3.1 - Global Variables
int Mode;					// Used to toggle the mode, 0 = wave, 1 =  keyscan
int SW1;					// Switch 1
int SW2;  					// Switch 2
int WaveM;	                // waveform mode: 0 - 3
int LPFM;		            // Low Pass Filter Mode: 0-3 on; 4-7 off
int LPFCount = 0;	        // 32-bit count
int period = 16000;         // period for SYSTICK, default 1ms
volatile unsigned long DAC;	// DAC output value
int SWI = 0;		        // Sine Wave index: 12 entries

//  3.3 - 12 sample wave table, 30 degree steps
//	This is given in the lab resources
int SinT[] = {0x80, 0xC0, 0xEE, 0xFF, 0xEE, 0xC0, 0x80, 0x40, 0x12, 0x00, 0x12, 0x40};
int TriT[] = {0x80, 0xAA, 0xD4, 0xFE, 0xD4, 0xAA, 0x80, 0x56, 0x2C, 0x02, 0x2C, 0x56};
int SquT[] = {0, 0, 0, 0, 0, 0, 255, 255, 255, 255, 255, 255};

//  3.4 - KeyScan mode variables
int columnValue;		// Keyboard column drive
int rowValue;			// Keyboard row input
int columnFinal;			// Stores the column index of the key being pressed
int rowFinal;			// Stores the row index of the key being pressed

int keyBinary; 		// Final encoded row and column values
int keyHex; 		// Same as keyBinary but in hex code

// The numbers that are printed out is not the same as how the pad/computer indexes the underlying buttons
// This array has each key indexed by how the computer sees it
int KeyTable[] = {0xD, 0xC, 0xB, 0xA, 0xF, 9, 6, 3, 0, 8, 5, 2, 0xE, 7, 4, 1};

// State variable to help us check if a key is pressed at all
int KeyDetect;
int KeyState;			// key string state variable
int KeyValid;			// valid key found
int KeyString;          // string of detected keys

//  3.5 - ADC data
volatile unsigned long AIN0; // input from 12-bit ADC on PE3

//  3.6 - Function Prototypes
void Delay(void);
void NVIC_Init(int);			// added NVIC function, fixed value
void PortF_Init(void);		    // set up Port F for Switches and LEDs
void KBD_Init(void);			// set up Port C & D for 4x4 keyboard
void DAC_Init(void);			// set up Port B for DAC	
void ADC_Init(void);		    // add ADC0 function on PE3

//  4.0 - Main
int main(void){    		// start here, and slowly add QC components
	NVIC_Init(16000); 	// initialize Systick 1 ms	
    PortF_Init();       // initialize Port F: SW & LEDs 
	ADC_Init();			// initialize Port E: ADC
	DAC_Init();			// initialize Port B: DAC 
	KBD_Init();			// initialize Ports C & D: 4x4 keyboard 

    // Begin while loop.
    while(1){

// 4.1 - Choose main mode from switches		
    SW1 = GPIO_PORTF_DATA_R&0x10; 	// read PF4 into SW1
    SW2 = GPIO_PORTF_DATA_R&0x01; 	// read PF0 into SW2
		if (SW1==0) Mode = 0; 
		if (SW2==0) Mode = 1;
				
//  4.2 - Wave Generation mode (default) - press SW1 
		if (Mode==0) {								// If wave mode:		
		    NVIC_Init(period); 	// Call Systick initialization computed period		
		    GPIO_PORTF_DATA_R = 0x02;				// indicate RED LED
            GPIO_PORTB_DIR_R = 0xFF;        // restore PB7-PB0 output 
//  4.2.1 capture current ADC input	
    ADC0_PSSI_R |= 8;						// 7) start a conversion at sequence 
    while((ADC0_RIS_R & 8)==0);	// 8) wait for conversion to complete
		AIN0 = ADC0_SSFIFO3_R;			// 9) capture the results
		ADC0_ISC_R = 8;						  // 10) clear completion flag 
		Delay();			// wait specified time		
//  4.2.2 choose WaveM from R1 potentiometer
		WaveM = (AIN0>>10) & 3;			// clip top 2 bits of ADC input
		SWI+=1;				// step wave index (0-11, for 30 degree steps)
//  4.2.3  choose 1 of 4 Waveform types:
		if(SWI==12)	SWI=0;	// 12 samples, 30 degrees/sample		
		if(WaveM==0) DAC = SWI * 23;	// 12 sample ramp, 00 to FD		
    if(WaveM==1) DAC = SquT[SWI]; // 12 sample square wave, 0 or FF			
    if(WaveM==2) DAC = SinT[SWI];	// 12 sample sine wave	
		if(WaveM==3) DAC = TriT[SWI]; // 12 sample triangle wave
//  4.2.4   insert code for amplitude and DC offset (option)
    GPIO_PORTB_DATA_R = DAC & 0xFF;	// output DAC to PB
//  4.2.5   automatic code to drive low pass filter
		LPFCount +=1;
		LPFM = (LPFCount>>11) & 7;	// automatically generated
		GPIO_PORTE_DATA_R = LPFM;		// control 4052 4x2 MUX				
//	  GPIO_PORTB_DATA_R = DAC;		
		} 	// end Wave mode
//  4.3 Keyboard Scan Mode - press SW2
		if (Mode==1)	{							// begin key scan mode:							
		GPIO_PORTB_DIR_R = 0x3F;		// turn off PB7-6; keep PB5-0 on
		GPIO_PORTE_DATA_R = 0;			// turn of LPF		
		Delay();
//  detect any keys
//  4.3.1  scan all 4 columns, PC7-4, by driving them all low
		GPIO_PORTC_DATA_R =		0;	// Drive all column ports
		Delay();											// wait for ports to settle	
//  4.3.2 read row ports on PD3-0
		rowValue = (GPIO_PORTD_DATA_R & 0x0F);	// capture key row
		if (rowValue==0x0F)	{						// no key found, all rows high/off
//  4.3.3   no key active, negation debounce
			GPIO_PORTF_DATA_R = 0x08;		// indicatoe GREEN
		} // placeholder for key debounce
//  4.3.4   key active, assertion debounce
		else	{												// found a key, KeyDetect goes high
			GPIO_PORTF_DATA_R = 0x04;		// indicate BLUE	
			// placeholder for key debounce and key string assembly
		}
// 4.3.5 output key detection status on Port B - placeholder
// 4.3.6 encode the detected key row - placeholder
// 4.3.7 Encode key position code to corresponding hex value - placeholder
	//	} // end found a key			
		}   // end Key Scan mode
  }  // end while
}		// end main

// 5.0 Subroutine Functions:
// 5.1 Initialize Systick timer
void NVIC_Init(int period){
	NVIC_ST_CTRL_R = 0;					// turn off Systick
	NVIC_ST_RELOAD_R = period-1;// configure Systick for new period
  NVIC_ST_CTRL_R = 5;		}			// configure Systick for auto reload	

// 5.2 initialize port F pins for input and output
// PF4 and PF0 are inputs SW1 and SW2 respectively
// PF3, PF2 and PF1 are outputs to the green, blue and red LEDs
void PortF_Init(void){ 
  SYSCTL_RCGC2_R |= 0x0000003E;     // 1) PF clock  (extended)           
  GPIO_PORTF_LOCK_R = 0x4C4F434B;   // 2) unlock PortF 
  GPIO_PORTF_CR_R = 0x1F;           // 3) allow changes to PF4-0       
  GPIO_PORTF_AMSEL_R = 0x00;        // 4) disable analog function
  GPIO_PORTF_PCTL_R = 0x00000000;   // 5) GPIO clear bit PCTL  
  GPIO_PORTF_DIR_R = 0x0E;          // 6) PF4,PF0 input, PF3,PF2,PF1 output   
  GPIO_PORTF_PUR_R = 0x11;          // 7) enable pullup resistors on PF4,PF0       
  GPIO_PORTF_DEN_R = 0x1F;   }      // 8) enable digital pins PF4-PF0  

// 5.3 initialize keyboard ports: PC7-4 columns; PD3-0 rows
void KBD_Init(void) {
//	SYSCTL_RCGC2_R |= 0x0C;           // 1) PC & PD clocks
	GPIO_PORTC_AMSEL_R = 0x00;        // 2) disable analog function
  GPIO_PORTC_AFSEL_R = 0x00;        // 3) no alternate function	
	GPIO_PORTC_DEN_R |= 0xF0;         // 4) enable digital pins PC7-PC4  
  GPIO_PORTC_DIR_R |= 0xF0;         // 5) PC7-PC4 output - turn off PC3-PC0
  GPIO_PORTD_AMSEL_R = 0x00;        // 6) disable analog function
	GPIO_PORTC_AFSEL_R = 0x00;        // 7) no alternate function	
	GPIO_PORTD_DEN_R |= 0x0F;         // 8) enable digital pins PD3-PD0 
  GPIO_PORTD_DIR_R &= 0x00;         // 5) PD3-PD0 input - PD7-PD4 ignored  	
  GPIO_PORTD_PUR_R = 0x0F;     }    // 7) enable pullup resistors on PD3-PD0 

// 5.4 initialize DAC output port: PB7-0
void DAC_Init(void)  {
//	SYSCTL_RCGC2_R |= 0x02;           // 1) PB clock
	GPIO_PORTB_AMSEL_R = 0x00;        // 2) disable analog function
  GPIO_PORTB_AFSEL_R = 0x00;        // 3) no alternate function	
	GPIO_PORTB_DEN_R = 0xFF;          // 4) enable digital pins PB7-PB0  
  GPIO_PORTB_DIR_R = 0xFF;    }     // 5) PB7-PB0 output   

// 5.5 initialize ADC input on PE3 - compare to Mazidi Ch7 p187, P7-1
void ADC_Init(void){volatile unsigned long AIN0; 
//	SYSCTL_RCGC2_R |= 0x10;            // 0) PE clock enable
	SYSCTL_RCGCADC_R |= 1;						 // 1) enable clock for ADC0	
  GPIO_PORTE_AFSEL_R |= 8;           // enable alternate function on PE3 
  GPIO_PORTE_DEN_R = 7;       		   // disable digital pin PE3, enable PE2-PE0	
  GPIO_PORTE_AMSEL_R |= 8;           // enable analog function PE3		
  GPIO_PORTE_DIR_R = 7;              // PE3 input, PE2,PE1,PE0 output 
	ADC0_ACTSS_R &= ~8;	    	  			 // 2) disable SS3 during configuration
	ADC0_EMUX_R &= ~0xF000;					   // 3) software trigger conversion
	ADC0_SSMUX3_R = 0;						  	 // 4) select input from channel 0
	ADC0_SSCTL3_R |= 6;		      			 // 5) sample and set time at 1st sample
	ADC0_IM_R |= (1<<3);								 // 14) enable imterrupt mask for SS3
	ADC0_ACTSS_R |= 8;			    			 // 6) enable ADC0 sequencer 0
}
// 5.6 Delay function, using Systick, 
void Delay(void){
	while ((NVIC_ST_CTRL_R & 0x10000) == 0);
}