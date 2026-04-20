/*

*/
#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/system/system.h"
#include "mcc_generated_files/system/pins.h"
#include "mcc_generated_files/pwm/sccp1.h"
#include "mcc_generated_files/dma/dma.h"
#include <stdint.h>


/*
    Main application
*/

uint16_t pwmData[10] = {900, 1800, 2700, 3600, 4500,
                        5400, 6300, 7200, 8100, 9000};


void SCCP1_PWM_Callback(void){
    IO_RD2_Toggle();
}

void DMA_Channel0_CallBack(void) {
    // All 10 transfers done — manually reset and re-arm
    DMASRC0 = (uint16_t)&pwmData[0];  // Reset source to array start
    DMACNT0 = 9;                       // Reset counter (0-indexed = 10 transfers)
    DMA_ChannelEnable(DMA_CHANNEL_0);  // Re-enable channel
}

int main(void)
{
    SYSTEM_Initialize();

    // Set source address before starting
    DMASRC0 = (uint16_t)&pwmData[0];
    // or
    // DMA_SourceAddressSet(DMA_CHANNEL_0, (uint16_t)&pwmData[0]);

    DMADST0 = 0x96C;  // CCP1RBL -> CCP1RBL is the SCCP1 pulse width (duty) register at SFR address 0x96C.
    // or
    // DMA_DestinationAddressSet(DMA_CHANNEL_0, (uint16_t)&CCP1RB);

    DMACNT0 = 9;     // 10 transfers
    
    DMA_ChannelEnable(DMA_CHANNEL_0);

    while(1)
    {
    }    
}