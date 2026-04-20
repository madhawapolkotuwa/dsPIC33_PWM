/**
 * DMA Generated Driver Source File
 * 
 * @file      dma.c
 * 
 * @ingroup   dmadriver
 * 
 * @brief     This is the generated driver source file for DMA driver
 *
 * @skipline @version   Firmware Driver Version 1.1.4
 *
 * @skipline @version   PLIB Version 1.4.4
 *
 * @skipline  Device : dsPIC33CH512MP508
*/

/*
? [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/

// Section: Included Files

#include <stddef.h> 
#include "../dma.h"

// Section: File specific functions

static void (*DMA_ChannelHandler)(enum DMA_CHANNEL channel) = NULL;

// Section: Driver Interface

const struct DMA_INTERFACE DMA = {
    .Initialize                 = &DMA_Initialize,
    .Deinitialize               = &DMA_Deinitialize,
    .ChannelEnable              = &DMA_ChannelEnable,
    .ChannelDisable             = &DMA_ChannelDisable,
    .TransferCountSet           = &DMA_TransferCountSet,
    .TransferCountGet           = &DMA_TransferCountGet,
    .SoftwareTriggerEnable      = &DMA_SoftwareTriggerEnable,
    .SourceAddressSet           = &DMA_SourceAddressSet,
    .DestinationAddressSet      = &DMA_DestinationAddressSet,
    .IsSoftwareRequestPending   = &DMA_IsSoftwareRequestPending,
    .ChannelCallbackRegister = &DMA_ChannelCallbackRegister,
    .ChannelTasks = &DMA_ChannelTasks,
};
// Section: Driver Interface Function Definitions

void DMA_Initialize (void) 
{ 
    // DMAEN disabled; PRSSEL Fixed priority; 
    DMACON = ((uint16_t)0x0 | 0x01U) & 0x7FFFU; //The module is disabled, till other settings are configured.
    // LADDR 4096; 
    DMAL= 0x1000U;
    // HADDR 53247; 
    DMAH= 0xCFFFU;

    // CHEN0 enabled; DAMODE0 Unchanged; TRMODE0 Repeated One-Shot; CHREQ0 disabled; RELOAD0 enabled; SIZE0 16 bit; NULLW0 disabled; SAMODE0 Incremented; 
    DMACH0 = (0x245U & 0xFFFEU); //The channel is disabled, till other settings are configured.
    // HALFIF disabled; LOWIF disabled; HALFEN disabled; DONEIF disabled; OVRUNIF disabled; CHSEL0 Main SCCP1; HIGHIF disabled; 
    DMAINT0= 0x100U;
    // SADDR0 0; 
    DMASRC0= 0x0U;
    // DADDR0 2412; 
    DMADST0= 0x96CU;
    // CNT0 9; 
    DMACNT0= 0x9U;
    // Clearing Channel 0 Interrupt Flag;
    IFS0bits.DMA0IF = 0U;
    // Enabling Channel 0 Interrupt
    IEC0bits.DMA0IE = 1U;

    // CHEN1 disabled; SAMODE1 Unchanged; SIZE1 16 bit; DAMODE1 Unchanged; CHREQ1 disabled; RELOAD1 disabled; TRMODE1 One-Shot; NULLW1 disabled; 
    DMACH1 = (0x0U & 0xFFFEU); //The channel is disabled, till other settings are configured.
    // HALFIF disabled; LOWIF disabled; HALFEN disabled; DONEIF disabled; OVRUNIF disabled; HIGHIF disabled; CHSEL1 ; 
    DMAINT1= 0x0U;
    // SADDR1 0; 
    DMASRC1= 0x0U;
    // DADDR1 0; 
    DMADST1= 0x0U;
    // CNT1 0; 
    DMACNT1= 0x0U;
    // Clearing Channel 1 Interrupt Flag;
    IFS0bits.DMA1IF = 0U;

    // SAMODE2 Unchanged; CHEN2 disabled; SIZE2 16 bit; DAMODE2 Unchanged; CHREQ2 disabled; RELOAD2 disabled; NULLW2 disabled; TRMODE2 One-Shot; 
    DMACH2 = (0x0U & 0xFFFEU); //The channel is disabled, till other settings are configured.
    // HALFIF disabled; LOWIF disabled; HALFEN disabled; DONEIF disabled; OVRUNIF disabled; HIGHIF disabled; CHSEL2 ; 
    DMAINT2= 0x0U;
    // SADDR2 0; 
    DMASRC2= 0x0U;
    // DADDR2 0; 
    DMADST2= 0x0U;
    // CNT2 0; 
    DMACNT2= 0x0U;
    // Clearing Channel 2 Interrupt Flag;
    IFS1bits.DMA2IF = 0U;

    // SAMODE3 Unchanged; CHEN3 disabled; SIZE3 16 bit; DAMODE3 Unchanged; TRMODE3 One-Shot; NULLW3 disabled; CHREQ3 disabled; RELOAD3 disabled; 
    DMACH3 = (0x0U & 0xFFFEU); //The channel is disabled, till other settings are configured.
    // HALFIF disabled; LOWIF disabled; HALFEN disabled; DONEIF disabled; OVRUNIF disabled; CHSEL3 ; HIGHIF disabled; 
    DMAINT3= 0x0U;
    // SADDR3 0; 
    DMASRC3= 0x0U;
    // DADDR3 0; 
    DMADST3= 0x0U;
    // CNT3 0; 
    DMACNT3= 0x0U;
    // Clearing Channel 3 Interrupt Flag;
    IFS1bits.DMA3IF = 0U;

    // CHEN4 disabled; DAMODE4 Unchanged; TRMODE4 One-Shot; CHREQ4 disabled; RELOAD4 disabled; SIZE4 16 bit; NULLW4 disabled; SAMODE4 Unchanged; 
    DMACH4 = (0x0U & 0xFFFEU); //The channel is disabled, till other settings are configured.
    // HALFIF disabled; LOWIF disabled; HALFEN disabled; DONEIF disabled; OVRUNIF disabled; HIGHIF disabled; CHSEL4 ; 
    DMAINT4= 0x0U;
    // SADDR4 0; 
    DMASRC4= 0x0U;
    // DADDR4 0; 
    DMADST4= 0x0U;
    // CNT4 0; 
    DMACNT4= 0x0U;
    // Clearing Channel 4 Interrupt Flag;
    IFS1bits.DMA4IF = 0U;

    // SIZE5 16 bit; DAMODE5 Unchanged; CHEN5 disabled; SAMODE5 Unchanged; CHREQ5 disabled; RELOAD5 disabled; TRMODE5 One-Shot; NULLW5 disabled; 
    DMACH5 = (0x0U & 0xFFFEU); //The channel is disabled, till other settings are configured.
    // CHSEL5 ; HALFIF disabled; LOWIF disabled; HALFEN disabled; DONEIF disabled; OVRUNIF disabled; HIGHIF disabled; 
    DMAINT5= 0x0U;
    // SADDR5 0; 
    DMASRC5= 0x0U;
    // DADDR5 0; 
    DMADST5= 0x0U;
    // CNT5 0; 
    DMACNT5= 0x0U;
    // Clearing Channel 5 Interrupt Flag;
    IFS2bits.DMA5IF = 0U;
	
    DMA_ChannelCallbackRegister(&DMA_ChannelCallback);
    
    //Enable DMA
    DMACONbits.DMAEN = 1U; 
    
    //Enable DMA Channel 0
    DMACH0bits.CHEN = 1U;
}

void DMA_Deinitialize (void) 
{   
    DMACONbits.DMAEN = 0U; 
    
    DMACH0bits.CHEN = 0U;
    DMACH1bits.CHEN = 0U;
    DMACH2bits.CHEN = 0U;
    DMACH3bits.CHEN = 0U;
    DMACH4bits.CHEN = 0U;
    DMACH5bits.CHEN = 0U;
    
    DMACON= 0x0U;
    DMAL= 0x0U;
    DMAH= 0x0U;
    
    DMACH0 = 0x0U; 
    DMAINT0 = 0x0U; 
    DMASRC0 = 0x0U; 
    DMADST0 = 0x0U; 
    DMACNT0 = 0x1U; 
    IFS0bits.DMA0IF = 0U;
    IEC0bits.DMA0IE = 0U;
    DMACH1 = 0x0U; 
    DMAINT1 = 0x0U; 
    DMASRC1 = 0x0U; 
    DMADST1 = 0x0U; 
    DMACNT1 = 0x1U; 
    IFS0bits.DMA1IF = 0U;
    DMACH2 = 0x0U; 
    DMAINT2 = 0x0U; 
    DMASRC2 = 0x0U; 
    DMADST2 = 0x0U; 
    DMACNT2 = 0x1U; 
    IFS1bits.DMA2IF = 0U;
    DMACH3 = 0x0U; 
    DMAINT3 = 0x0U; 
    DMASRC3 = 0x0U; 
    DMADST3 = 0x0U; 
    DMACNT3 = 0x1U; 
    IFS1bits.DMA3IF = 0U;
    DMACH4 = 0x0U; 
    DMAINT4 = 0x0U; 
    DMASRC4 = 0x0U; 
    DMADST4 = 0x0U; 
    DMACNT4 = 0x1U; 
    IFS1bits.DMA4IF = 0U;
    DMACH5 = 0x0U; 
    DMAINT5 = 0x0U; 
    DMASRC5 = 0x0U; 
    DMADST5 = 0x0U; 
    DMACNT5 = 0x1U; 
    IFS2bits.DMA5IF = 0U;
    
}

void DMA_ChannelCallbackRegister(void(*callback)(enum DMA_CHANNEL channel))
{
    if(NULL != callback)
    {
        DMA_ChannelHandler = callback;
    }
}

void __attribute__ ((weak)) DMA_ChannelCallback (enum DMA_CHANNEL channel)
{ 
    (void)channel;
} 

        /* cppcheck-suppress misra-c2012-8.4
        *
        * (Rule 8.4) REQUIRED: A compatible declaration shall be visible when an object or 
        * function with external linkage is defined
        *
        * Reasoning: Interrupt declaration are provided by compiler and are available
        * outside the driver folder
        */
void __attribute__ ( ( interrupt, no_auto_psv ) ) _DMA0Interrupt( void )
{
    if(NULL != DMA_ChannelHandler)
    {
        (*DMA_ChannelHandler)(DMA_CHANNEL_0);
    }
	
    IFS0bits.DMA0IF = 0U;
}

void DMA_ChannelTasks( void )
{   
	if(IFS0bits.DMA1IF == 1)
	{
        if(NULL != DMA_ChannelHandler)
        {
		    (*DMA_ChannelHandler)(DMA_CHANNEL_1);
        }
		
		IFS0bits.DMA1IF = 0U;
	}
	if(IFS1bits.DMA2IF == 1)
	{
        if(NULL != DMA_ChannelHandler)
        {
		    (*DMA_ChannelHandler)(DMA_CHANNEL_2);
        }
		
		IFS1bits.DMA2IF = 0U;
	}
	if(IFS1bits.DMA3IF == 1)
	{
        if(NULL != DMA_ChannelHandler)
        {
		    (*DMA_ChannelHandler)(DMA_CHANNEL_3);
        }
		
		IFS1bits.DMA3IF = 0U;
	}
	if(IFS1bits.DMA4IF == 1)
	{
        if(NULL != DMA_ChannelHandler)
        {
		    (*DMA_ChannelHandler)(DMA_CHANNEL_4);
        }
		
		IFS1bits.DMA4IF = 0U;
	}
	if(IFS2bits.DMA5IF == 1)
	{
        if(NULL != DMA_ChannelHandler)
        {
		    (*DMA_ChannelHandler)(DMA_CHANNEL_5);
        }
		
		IFS2bits.DMA5IF = 0U;
	}
}