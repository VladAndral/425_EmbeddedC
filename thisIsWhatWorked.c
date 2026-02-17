//// 2.0  Declarations
//#define SYSCTL_RCGC2_R          (*((volatile unsigned long *)0x400FE108))
//#define SYSCTL_RCGCADC_R        (*((volatile unsigned long *)0x400FE638))

//// Port F (LEDs)
//#define GPIO_PORTF_DATA_R       (*((volatile unsigned long *)0x400253FC))
//#define GPIO_PORTF_DIR_R        (*((volatile unsigned long *)0x40025400))
//#define GPIO_PORTF_AFSEL_R      (*((volatile unsigned long *)0x40025420))
//#define GPIO_PORTF_PUR_R        (*((volatile unsigned long *)0x40025510))
//#define GPIO_PORTF_DEN_R        (*((volatile unsigned long *)0x4002551C))
//#define GPIO_PORTF_LOCK_R       (*((volatile unsigned long *)0x40025520))
//#define GPIO_PORTF_CR_R         (*((volatile unsigned long *)0x40025524))
//#define GPIO_PORTF_AMSEL_R      (*((volatile unsigned long *)0x40025528))
//#define GPIO_PORTF_PCTL_R       (*((volatile unsigned long *)0x4002552C))

//// Port E (ADC Input)
//#define GPIO_PORTE_AFSEL_R      (*((volatile unsigned long *)0x40024420))
//#define GPIO_PORTE_DEN_R        (*((volatile unsigned long *)0x4002451C))
//#define GPIO_PORTE_AMSEL_R      (*((volatile unsigned long *)0x40024528))

//// Port B (DAC Output)
//#define GPIO_PORTB_DATA_R       (*((volatile unsigned long *)0x400053FC))
//#define GPIO_PORTB_DIR_R        (*((volatile unsigned long *)0x40005400))
//#define GPIO_PORTB_DEN_R        (*((volatile unsigned long *)0x4000551C))
//#define GPIO_PORTB_AMSEL_R      (*((volatile unsigned long *)0x40005528))

//// Systick Timer
//#define NVIC_ST_RELOAD_R        (*((volatile unsigned long *)0xE000E014))
//#define NVIC_ST_CTRL_R          (*((volatile unsigned long *)0xE000E010))
//#define PERIOD_1KHZ             40000 // For 1ms sampling period

//// ADC
//#define ADC0_ACTSS_R            (*((volatile unsigned long *)0x40038000))
//#define ADC0_EMUX_R             (*((volatile unsigned long *)0x40038014))
//#define ADC0_SSMUX3_R           (*((volatile unsigned long *)0x400380A0))
//#define ADC0_SSCTL3_R           (*((volatile unsigned long *)0x400380A4))
//#define ADC0_PSSI_R             (*((volatile unsigned long *)0x40038028))
//#define ADC0_SSFIFO3_R          (*((volatile unsigned long *)0x400380A8))
#define ADC0_RIS_R              (*((volatile unsigned long *)0x40038004))
//#define ADC0_ISC_R              (*((volatile unsigned long *)0x4003800C))


// 2.1 master port clock
#define SYSCTL_RCGC2_R (*((volatile unsigned long *)0x400FE108))

// 2.2 GPIO Port F
#define GPIO_PORTF_DATA_R (*((volatile unsigned long *)0x400253FC))
#define GPIO_PORTF_DIR_R (*((volatile unsigned long *)0x40025400))
#define GPIO_PORTF_AFSEL_R (*((volatile unsigned long *)0x40025420))
#define GPIO_PORTF_PUR_R (*((volatile unsigned long *)0x40025510))
#define GPIO_PORTF_DEN_R (*((volatile unsigned long *)0x4002551C))
#define GPIO_PORTF_LOCK_R (*((volatile unsigned long *)0x40025520))
#define GPIO_PORTF_CR_R (*((volatile unsigned long *)0x40025524))
#define GPIO_PORTF_AMSEL_R (*((volatile unsigned long *)0x40025528))
#define GPIO_PORTF_PCTL_R (*((volatile unsigned long *)0x4002552C))

// 2.3 NVIC = Systick
#define NVIC_ST_RELOAD_R (*((volatile unsigned long *)0xE000E014))
#define NVIC_ST_CTRL_R (*((volatile unsigned long *)0xE000E010))

// 2.4 GPIO Port E
#define GPIO_PORTE_DATA_R (*((volatile unsigned long *)0x400243FC))
#define GPIO_PORTE_DIR_R (*((volatile unsigned long *)0x40024400))
#define GPIO_PORTE_AFSEL_R (*((volatile unsigned long *)0x40024420))
#define GPIO_PORTE_PUR_R (*((volatile unsigned long *)0x40024510))
#define GPIO_PORTE_DEN_R (*((volatile unsigned long *)0x4002451C))
#define GPIO_PORTE_CR_R (*((volatile unsigned long *)0x40024524))
#define GPIO_PORTE_AMSEL_R (*((volatile unsigned long *)0x40024528))
#define GPIO_PORTE_PCTL_R (*((volatile unsigned long *)0x4002452C))

// 2.5 ADC AINO (PE3)
#define SYSCTL_RCGCADC_R (*((volatile unsigned long *)0x400FE638))
#define ADC0_ACTSS_R (*((volatile unsigned long *)0x40038000))
#define ADC0_EMUX_R (*((volatile unsigned long *)0x40038014))
#define ADC0_SSMUX3_R (*((volatile unsigned long *)0x400380A0))
#define ADC0_SSCTL3_R (*((volatile unsigned long *)0x400380A4))
#define ADC0_PSSI_R (*((volatile unsigned long *)0x40038028))
#define ADC0_SSFIFO3_R (*((volatile unsigned long *)0x400380A8))
#define ADC0_IM_R (*((volatile unsigned long *)0x40038008))
#define ADC0_ISC_R (*((volatile unsigned long *)0x4003800C))
#define ADCO_RIS_R (*((volatile unsigned long *)0x40038004))
#define ADC0_SSPRI_R (*((volatile unsigned long *)0x40038020))

// 2.6 GPIO Port D
#define GPIO_PORTD_DATA_R (*((volatile unsigned long *)0x400073FC))
#define GPIO_PORTD_DIR_R (*((volatile unsigned long *)0x40007400))
#define GPIO_PORTD_AFSEL_R (*((volatile unsigned long *)0x40007420))
#define GPIO_PORTD_PUR_R (*((volatile unsigned long *)0x40007510))
#define GPIO_PORTD_DEN_R (*((volatile unsigned long *)0x4000751C))
#define GPIO_PORTD_CR_R (*((volatile unsigned long *)0x40007524))
#define GPIO_PORTD_AMSEL_R (*((volatile unsigned long *)0x40007528))

// 2.7 GPIO Port C
#define GPIO_PORTC_DATA_R (*((volatile unsigned long *)0x400063FC))
#define GPIO_PORTC_DIR_R (*((volatile unsigned long *)0x40006400))
#define GPIO_PORTC_AFSEL_R (*((volatile unsigned long *)0x40006420))
#define GPIO_PORTC_PUR_R (*((volatile unsigned long *)0x40006510))
#define GPIO_PORTC_DEN_R (*((volatile unsigned long *)0x4000651C))
#define GPIO_PORTC_CR_R (*((volatile unsigned long *)0x40006524))
#define GPIO_PORTC_AMSEL_R (*((volatile unsigned long *)0x40006528))

// 2.8 GPIO Port B
#define GPIO_PORTB_DATA_R (*((volatile unsigned long *)0x400053FC))
#define GPIO_PORTB_DIR_R (*((volatile unsigned long *)0x40005400))
#define GPIO_PORTB_AFSEL_R (*((volatile unsigned long *)0x40005420))
#define GPIO_PORTB_PUR_R (*((volatile unsigned long *)0x40005510))
#define GPIO_PORTB_DEN_R (*((volatile unsigned long *)0x4000551C))
#define GPIO_PORTB_CR_R (*((volatile unsigned long *)0x40005524))
#define GPIO_PORTB_AMSEL_R (*((volatile unsigned long *)0x40005528))
	
// 3.0 DECLARATIONS SECTION
// 3.1 Global Variables
int Mode;           // $0=$wave, $1=$keyscan
int SW1;            // first switch
int SW2;            // second switch

// 3.2 Waveform mode variable
int WaveM;          // waveform mode: 0 - 3
int LPFM = 4;           // Low Pass Filter Mode: 0-3 on; 4-7 off
int LPFCount = 0;   // 32-bit count
int period = 40000; // period for SYSTICK, default 1ms
volatile unsigned long DAC; // DAC output value
int SWI = 0;        // Sine Wave index: 12 entries

// 3.3 12 sample wave table, 30 degree steps
int sinT[] = {0x80, 0xC0, 0xEE, 0xFF, 0xEE, 0xC0, 0x80, 0x40, 0x12, 0x00, 0x12, 0x40};
int TriT[] = {0x80, 0xAA, 0xD4, 0xFE, 0xD4, 0xAA, 0x80, 0x56, 0x20, 0x02, 0x20, 0x56};
int SquT[] = {0, 0, 0, 0, 0, 0, 255, 255, 255, 255, 255, 255};

// 3.4 KeyScan mode variables
int KeyColumn;      // Keyboard column drive
int KeyRow;         // Keyboard row input
int KeyColIndex;
int KeyRowIndex;
int KeyCode;
int KeyHex;
int KeyDetect;      // emperical key detect
int KeyState;       // key string state variable
int KeyValid;       // valid key found
int KeyString;      // string of detected keys
int KeyTable[] = {0xD, 0xC, 0xB, 0xA, 0xF, 9, 6, 3, 0, 8, 5, 2, 0xE, 7, 4, 1};

// 3.5 ADC data
volatile unsigned long AIN0; // input from 12-bit ADC on PE3
#define PERIOD_1KHZ             40000 // For 1ms sampling period

// Forward Declarations
void PortF_Init(void);
void PortB_Init(void);
void ADC_Init(void);
void Systick_Init(int period);
void Delay(void);

// ***************************************************************************************
// 4.0 Main Program
// ***************************************************************************************
int main(void) {
    // Initialization
    PortF_Init();
    PortB_Init();
    ADC_Init();
    Systick_Init(PERIOD_1KHZ);

    while(1) {
//        // 1. Start an ADC conversion
//        ADC0_PSSI_R = 0x0008;

//        // 2. Wait for the conversion to complete
//        while((ADC0_RIS_R & 0x08) == 0) {};

//        // 3. Read the 12-bit result
//        volatile unsigned long adc_result = ADC0_SSFIFO3_R & 0xFFF;

//        // 4. Update the LEDs with the top 3 bits
//        GPIO_PORTF_DATA_R = (adc_result >> 9) << 1;

//        // 5. Update the DAC with the top 8 bits
//        GPIO_PORTB_DATA_R = adc_result >> 4;

//        // 6. Clear the ADC completion flag
//        ADC0_ISC_R = 0x0008;

//        // 7. Wait for the Systick timer to control the sampling rate
//        Delay();
//				
				
//				GPIO_PORTB_DIR_R = 0xFF; // restore PB7-PB0 output
//				ADC0_PSSI_R |= 8; // start a conversion at sequence
//				while((ADC0_RIS_R & 8)==0); // wait for conversion to complete
//				volatile unsigned long AIN0 = ADC0_SSFIFO3_R; // capture the results
//				GPIO_PORTB_DATA_R = AIN0>>8; // shift capture so that 4 MSBs become LSBs
//				GPIO_PORTB_DATA_R &= 0xE; // mask to avoid interfering with SW2 reading
//				GPIO_PORTF_DATA_R = GPIO_PORTB_DATA_R; // set PF1, PF2, PF3 and leave PF0
//				ADC0_ISC_R = 8; // clear completion flag
//				Delay(); // wait specified time            NVIC_Init(period);          // Call Systick initialization computed period


					GPIO_PORTF_DATA_R = 0x05; 
					
					// 4.2.1 capture current ADC input
					GPIO_PORTB_DIR_R = 0xFF; // restore PB7-PB0 output
					ADC0_PSSI_R |= 8; // 7) start a conversion at sequence
					while ((ADCO_RIS_R & 8) == 0); // 8) wait for conversion to complete
					AIN0 = ADC0_SSFIFO3_R; // 9) capture the results
					ADC0_ISC_R = 8;        // 10) clear completion flag
					Delay();               // wait specified time
					
					// 4.2.2 capture and echo AIN0 to DAC
					GPIO_PORTF_DATA_R = (AIN0 >> 8) & 0xE; // capture ADC, right shift and clip
					DAC = (AIN0 >> 8);

					// 4.2.3 choose 1 of 4 Waveform types:
					WaveM = (AIN0 >> 10) & 3; // clip top 2 bits of ADC input
					SWI += 1; // step wave index (0-11, for 30 degree steps)
					/*
					if(SWI==12) SWI=0; // 12 samples, 30 degrees/sample
					if(WaveM==0) DAC=SWI*23; // 12 sample ramp, 00 to FD
					if(WaveM==1) DAC = SquT[SWI]; // 12 sample square wave, 0 or FF
					if(WaveM==2) DAC = SinT[SWI]; // 12 sample sine wave
					*/
					if(WaveM==3) DAC=TriT[SWI]; // 12 sample triangle wave
					
					// 4.2.4 insert code for amplitude and DC offset (option)
					GPIO_PORTB_DATA_R = DAC & 0xFF; // output DAC to PB
					
					// 4.2.5 automatic code to drive low pass filter
					LPFCount += 1;
					LPFM = (LPFCount >> 11) & 7; // automatically generated
					
					GPIO_PORTE_DATA_R = KeyHex & 7;
					GPIO_PORTB_DATA_R = DAC;
    }
}

// ***************************************************************************************
// 5.0 Subroutines
// ***************************************************************************************

void PortF_Init(void) {
    volatile unsigned long delay;
    SYSCTL_RCGC2_R |= 0x00000020;    // Activate clock for Port F
    delay = SYSCTL_RCGC2_R;         // Allow time for clock to start
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R = 0x1F;
    GPIO_PORTF_AMSEL_R = 0x00;
    GPIO_PORTF_PCTL_R = 0x00000000;
    GPIO_PORTF_DIR_R = 0x0E;        // PF3,2,1 are outputs for LEDs
    GPIO_PORTF_AFSEL_R = 0x00;
    GPIO_PORTF_PUR_R = 0x11;
    GPIO_PORTF_DEN_R = 0x1F;
}

void PortB_Init(void) {
    volatile unsigned long delay;
    SYSCTL_RCGC2_R |= 0x00000002;    // Activate clock for Port B
    delay = SYSCTL_RCGC2_R;         // Allow time for clock to start
    GPIO_PORTB_AMSEL_R &= ~0xFF;    // Disable analog on PB
    GPIO_PORTB_DIR_R |= 0xFF;       // Set PB7-0 as outputs
    GPIO_PORTB_DEN_R |= 0xFF;       // Enable digital I/O on PB7-0
}

void ADC_Init(void) {
    volatile unsigned long delay;
    // --- Port E and ADC Clock Setup ---
    SYSCTL_RCGC2_R |= 0x10;         // 1. Activate clock for Port E
    delay = SYSCTL_RCGC2_R;
    SYSCTL_RCGCADC_R |= 0x01;       // 2. Activate clock for ADC0
    delay = SYSCTL_RCGCADC_R;

    // --- Pin PE3 Configuration ---
    GPIO_PORTE_AFSEL_R |= 0x08;     // 3. Enable alternate function on PE3
    GPIO_PORTE_DEN_R &= ~0x08;      // 4. Disable digital I/O on PE3
    GPIO_PORTE_AMSEL_R |= 0x08;     // 5. Enable analog function on PE3

    // --- ADC Sequencer Configuration ---
    ADC0_ACTSS_R &= ~0x0008;        // 6. Disable sample sequencer 3 during setup
    ADC0_EMUX_R &= ~0xF000;         // 7. SS3 is software trigger
    ADC0_SSMUX3_R &= ~0x000F;       // 8. Clear channel, set to AIN0 (PE3)
    ADC0_SSCTL3_R = 0x0006;         // 9. No TS0 D0, yes IE0 END0
    ADC0_ACTSS_R |= 0x0008;         // 10. Enable sample sequencer 3
}

void Systick_Init(int period) {
    NVIC_ST_CTRL_R = 0;             // Disable Systick during setup
    NVIC_ST_RELOAD_R = period - 1;  // Set reload register
    NVIC_ST_CTRL_R = 0x05;          // Enable Systick with core clock
}

void Delay(void) {
    // Wait for the Systick timer's COUNT flag to be set
    while((NVIC_ST_CTRL_R & 0x10000) == 0) {};
}

