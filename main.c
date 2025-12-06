/**
 * Created by Parker Marron and Will Serface
 * for EEE4346C.0001 during the FA25 semester
 */

// Check all inputs into basys 3 board to detect trojans
#include <msp430fr6989.h>


// Define buttons, LEDs, stuff for interrupts
#define redLED BIT0 // Red LED at P1.0
#define greenLED BIT7 // Green LED at P9.7
#define BUT1 BIT1 // Button S1 at Port 1.1
#define BUT2 BIT2 // Button S2 at Port 1.2
//define result arrays and comparision variables
char expected[256] = {};
char received[256] = {};
int expected_out_recieved = 0;

// Define input array
    volatile unsigned char * const inputs[8] = {
    &P4OUT, // P4.0
    &P4OUT, // P4.1
    &P2OUT, // P2.0
    &P1OUT, // P1.4
    &P9OUT, // P9.3
    &P3OUT, // P3.2
    &P4OUT, // P4.2
    &P4OUT  // P4.3
};
const unsigned char Bits[8] = {
    BIT0, // P4.0
    BIT1, // P4.1
    BIT0, // P2.0
    BIT4, // P1.4
    BIT3, // P9.3
    BIT2, // P3.2
    BIT2, // P4.2
    BIT3  // P4.3
};

//output pins
    // volatile unsigned char * const outputs[] = {
    //     //output busses
    //     &P8IN // P8.4
    //     &P8IN, // P8.5
    //     &P8IN, // P8.6
    //     &P8IN, // P8.7
    //     &P9IN, // P9.0
    //     &P9IN, // P9.1
    //     &P9IN, // P9.5
    //     &P9IN  // P9.6
    // };

const unsigned char outputBits[8] = {
    BIT4, // P8.4
    BIT5, // P8.5
    BIT6, // P8.6
    BIT7, // P8.7
    BIT0, // P9.0
    BIT1, // P9.1
    BIT5, // P9.5
    BIT6  // P9.6
};

void mask(unsigned char value); //masks the input to set current pin on/off
void setOutput(int idex,int state);
int compareResults(void);
unsigned char readInputBus();

void main(void) {
    WDTCTL = WDTPW | WDTHOLD; // Stop the Watchdog timer
    // Enable the GPIO pins
    PM5CTL0 &= ~LOCKLPM5;
    // configure LEDs
    P1DIR |= redLED; // Configure pin as output
    P9DIR |= greenLED; // Configure pin as output
    P1OUT &= ~redLED; // Turn LED Off
    P9OUT &= ~greenLED; // Turn LED Off
    // Configure the buttons for interrupts
    P1DIR &= ~(BUT1|BUT2); // 0: input
    P1REN |= (BUT1|BUT2); // 1: enable built-in resistors
    P1OUT = (BUT1 | BUT2); // 1: built-in resistor is pulled up to Vcc
    P1IES |= (BUT1 | BUT2);// 1: interrupt on falling edge (0 for rising edge)
    P1IFG &= ~(BUT1 | BUT2);// 0: clear the interrupt flags
    P1IE |= (BUT1 | BUT2);// 1: enable the interrupts

    // configure LEDs
    P1DIR |= redLED; // Configure pin as output
    P9DIR |= greenLED; // Configure pin as output
    P1OUT &= ~redLED; // Turn LED Off
    P9OUT &= ~greenLED; // Turn LED Off
    
    // Configure input pins
    P4DIR |= BIT0;//P4.0 BIT0
    P4DIR |= BIT1;//P4.1 BIT1
    P2DIR |= BIT0;//P2.0 BIT2
    P1DIR |= BIT4;//P1.4 BIT3
    P9DIR |= BIT3;//P9.3 BIT4
    P3DIR |= BIT2;//P3.2 BIT5
    P4DIR |= BIT2;//P4.2 BIT6
    P4DIR |= BIT3;//P4.3 BIT7
    
    //turn off pins for now
    P4OUT &= ~BIT0;//P4.0 BIT0
    P4OUT &= ~BIT1;//P4.1 BIT1
    P2OUT &= ~BIT0;//P2.0 BIT2
    P1OUT &= ~BIT4;//P1.4 BIT3
    P9OUT &= ~BIT3;//P9.3 BIT4
    P3OUT &= ~BIT2;//P3.2 BIT5
    P4OUT &= ~BIT2;//P4.2 BIT6
    P4OUT &= ~BIT3;//P4.3 BIT7

    //Configure output recieve pins
    // === Configure MSP430 input pins to receive data from Basys 3 ===

    // Port 8: P8.4–P8.7  → inputs
    P8DIR &= ~(BIT4 | BIT5 | BIT6 | BIT7);  // 0 = input
    P8REN &= ~(BIT4 | BIT5 | BIT6 | BIT7);  // disable internal resistors
    P8OUT &= ~(BIT4 | BIT5 | BIT6 | BIT7);  // ensure no pull-up
    

    // Port 9: P9.0, P9.1, P9.5, P9.6  → inputs
    P9DIR &= ~(BIT0 | BIT1 | BIT5 | BIT6);  // 0 = input
    P9REN &= ~(BIT0 | BIT1 | BIT5 | BIT6);  // disable internal resistors
    P9OUT &= ~(BIT0 | BIT1 | BIT5 | BIT6);  // ensure no pull-up
    


  
    // Enable the global interrupt bit (call an intrinsic function, GIE)
    _enable_interrupts();
    
    for(;;){} //infinite loop, wait for inturrupts
    

}

//get specific pin to change
void setOutput(int index,int state) {
    
    if (state)
        *inputs[index] |= Bits[index];   // set bit high
    else
        *inputs[index] &= ~Bits[index];  // clear bit
}



//correctly mask input pins to send to board
void mask(unsigned char value) {
    int i;
    for (i = 0; i < 8; i++) {
        if (value & (1 << i))
            setOutput(i, 1);
        else
            setOutput(i, 0);
    }
}
//compare to determine discrepencies between golden and trojan
int compareResults(void) {
    int temp = 0;
    int i =0;
    for (i; i < 256; i++) {
        if (received[i] != expected[i]) {
            temp++;;  // mismatch found
        }
    }
    return temp;  //return differences
}

/*int readInputBus(){
    int bit = 0;
    int value = 0;
    for (bit = 0; bit < 8; bit++) {
        //volatile unsigned char *read;
        if (bit < 4) {
            if ((P8IN & outputBits[bit]) == outputBits[bit]) { // if the particular output recieve pin is high
            value |= (1 << bit);  // set value equal to all on bits
            }
        } else {
            if ((P9IN & outputBits[bit]) == outputBits[bit]) { // if the particular output recieve pin is high
            value |= (1 << bit);  // set value equal to all on bits
            }
        }
        
        
    }
    return value;
}

*/
unsigned char readInputBus() {
    unsigned char input, sum = 0;
    input = P8IN;
    sum |= (((input & 0x10)) ? 1 : 0) << 0;
    sum |= (((input & 0x20)) ? 1 : 0) << 1;
    sum |= (((input & 0x40)) ? 1 : 0) << 2;
    sum |= (((input & 0x80)) ? 1 : 0) << 3;
    input = P9IN;
    sum |= (((input & 0x01)) ? 1 : 0) << 0;
    sum |= (((input & 0x02)) ? 1 : 0) << 1;
    sum |= (((input & 0x40)) ? 1 : 0) << 2;
    sum |= (((input & 0x80)) ? 1 : 0) << 3;
    return sum;
}
//Inturrpt service routine
#pragma vector = PORT1_VECTOR; // Link the ISR to the vector
__interrupt void flash_ISR() {

    // Button 1 action: Receive golden design outputs
    if ( P1IFG & BUT1) { 
        P1IFG &= ~BUT1; //turn off button flag
        //prevent reading in new golden design input by mistake
        if(1){
            P1OUT ^= redLED; // toggle the red LED
            
            //take in golden output

            int i =0, j = 0;
            for(i; i<256; i++){
                mask((unsigned char)i);
                expected[i] = readInputBus();
                __delay_cycles(15000); // Adjust based on MCLK frequency
            }

            i = 0;    
            for(i;i<8; i++){
                setOutput(i, 0);
            }
            expected_out_recieved = 1;
        }
    }

    // Button 2 Action: recieve trojan input
    if ( P1IFG & BUT2) {

         P1IFG &= ~BUT2; // turn off button flag

        if (expected_out_recieved) { // check to make sure we have an expected set of values
            //reset mismatches for next set
            int misMatchs = 0;
            int i = 0;
            for (i; i < 256; i++) { //read in new set of trojan values
                mask(i);
                received[i] = readInputBus();
                __delay_cycles(15000);
            }

            misMatchs = compareResults(); // tally number of mismatches.
            printf("MisMatch: %d\n",misMatchs);
        }
    }
}