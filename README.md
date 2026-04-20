
# dsPIC33 PWM

## Video :-

[![Youtube Video](https://img.youtube.com/vi/pBUo0OMiJnQ/0.jpg)](https://www.youtube.com/watch?v=pBUo0OMiJnQ) 

## PWM CLOCK

```
PWM_CLK   = Master Clock / DIVSEL
```

## Frequency 
```
Frequency = PWM_CLK / (MPER + 1)
```

## Duty %
```
Duty %    = (PG1DC / (MPER + 1)) × 100
```

### Example - PWM Output Frequency (20kHz), Duty Cycle (0%)

**⊛　Setp 1 - PWM Clock(equivalent to TIM_CLK after prescaler)**
```
Master Clock  = FOSC = 180 MHz    ← PCLKCON.MCLKSEL = FOSC
DIVSEL        = 1:2               ← PCLKCON.DIVSEL  = 0x00 (÷2)
PWM_CLK       = 180 MHz / 2 = 90 MHz
```

**⊛　Setp 2 - Period Register MPER**
```
MPER + 1 = PWM_CLK / Frequency
MPER + 1 = 90,000,000 / 20,000
MPER + 1 = 4500
MPER     = 4499  =  0x1193   
```

**⊛　Setp 3 - Verify Period**
```
Period = (MPER + 1) / PWM_CLK
       = 4500 / 90,000,000
       = 50 µs  ✅  (= 1/20kHz)
```

**⊛　Setp 4 - Duty Cycle (equivalent to CCRx)**
```
PG1DC = (MPER + 1) × (Duty% / 100)

50% duty → PG1DC = 4500 × 0.50 = 2250
25% duty → PG1DC = 4500 × 0.25 = 1125
0% duty  → PG1DC = 0 
```


---------------------
---------------------
<br>

## 🔁 What is Sync/Trigger in SCCP PWM?

The `SCCP` (**Simultaneous Capture/Compare/PWM**) module can either run freely on its own timer,     
or it can be synchronized/triggered by an external or internal event.   
This is useful when you have multiple PWM channels that need to be aligned,     
or when PWM needs to start based on a hardware event.

## 📋 Sync/Trigger Source — What Each Option Means

#### 🔵 Main CLC1 / CLC2 / CLC3 Output    

`CLC` = Configurable Logic Cell    
A small programmable logic block inside the dsPIC33.    
It can combine signals (AND, OR, flip-flop, etc.) and output a pulse.    
If you've built a logic condition using `CLC`, you can use its output to **sync** or **trigger** your PWM.
>> Use case: Complex control logic where PWM must react to a combination of signals.

#### 🔵 Main External Interrupt INT0 / INT1 / INT2   
These are the physical external interrupt pins on the chip. A rising/falling edge on those pins can sync or trigger the PWM.
>> Use case: PWM starts or resets when an external hardware signal arrives (e.g., a sensor, encoder pulse, or another MCU's signal).

#### 🔵 Main (SCCP1 to SCCP7) OC/IC Event
Another SCCP module's Output Compare or Input Capture event. This allows chaining or aligning multiple SCCP/PWM channels together.
>> Use case: Multi-phase PWM (e.g., 3-phase motor control) where channels must be offset but synchronized.

#### 🔵 Module's Own Timer Sync Out 
The SCCP module uses its own internal timer's overflow/sync signal as the sync source.   
This is a self-referencing sync ➡ useful to keep the module locked to its own period boundary.
>> Use case: When you want the PWM output to re-sync to its own period start, avoiding drift in edge-aligned modes.

#### 🔵 None
The PWM runs completely free ➡ it uses only its own internal timer, starts immediately when enabled, and no external event controls it.
>> Use case: Simple standalone PWM output -  exactly what Examples 01, 02, 03 need.

#### 🔵 S1 (CMP1 to CMP3) Output
CMP = Analog Comparator ➡ when an analog signal crosses a threshold, the comparator output can trigger the PWM. This is used in power electronics (current-mode control, peak current limiting, etc.).
>> Use case: PWM duty cycle responds to analog feedback ➡ common in DC-DC converters and motor drives.


### ⚙️ Sync vs Trigger | What's the Difference?

|          |    **Sync**    |  **Trigger**   |
-----------|----------------|----------------|
What it does | Resets/aligns the PWM timer to the source event ➡ the PWM continues running but its period is re-aligned | The PWM timer is held stopped and only starts counting when the event arrives |
PWM output | Always running, period edges snap to source | PWM is off until triggered, then runs one cycle or continuously |
Use case | Multi-channel alignment, phase synchronization | One-shot PWM, event-driven PWM, synchronized start with external signal |
Analogy | Like resetting a stopwatch at a checkpoint while it keeps ticking | Like a starting gun ➡ PWM waits for the signal, then fires |

>> Sync ➡ keeps the PWM running but locks its edges to the source.     
>> Trigger ➡ is like a gate PWM waits until the event, then starts.

----

### 💡 Why "None" + "Interrupt Driven" is the Right Choice Here

None = our PWM is self-contained and starts immediately when PWM1_Start() is called ➡　perfect for standalone examples 　  
Interrupt Driven ➡ even though Examples 01–03 don't use the interrupt actively,    
enabling it now means the PWM period-end interrupt is wired up,     　      
which becomes the DMA trigger for Example 04 without needing to reconfigure the module

<br>

-----------------------------------------------

### Example 01 — 10kHz, 50% Duty


```
FOSC = 8MHz
FOSC/2 = 4MHz
```

So the actual register values need to be:
```
FP = 4MHz
Period = FP / Frequency = 4,000,000 / 10,000 = 400 counts   → PRL = 400
Duty   = Period × Duty% = 400 × 50% = 200 counts            → CMPB = 200

Counter:  0 -------- 200 -------- 400
Output:   |   HIGH    |    LOW     |
Duty:     |←-- 50% --→|
```
![](PWM_ex01.png)
![](example01.png)

### Example 02 — 10kHz, 30% Duty

```
MPER   = 400
PG1DC  = 120      ← 30% of 400

PWM FREQ = 4MHz / 400 = 10kHz ✅
Duty     = 120 / 400  = 30%   ✅

// PRL 400; U
CCP1PRL = 0x190U;
// CMPB 120; U
CCP1RB = 0x78U;
```
![](example02.png)

### Example 03 — 100kHz, 40% Duty
```
MPER = 4MHz / 100kHz = 40
PG1DC = 16         ← 40% of 40

PWM FREQ = 4MHz / 40 = 100kHz ✅
Duty     = 16 / 40   = 40%    ✅

// PRL 40; U
CCP1PRL = 0x28U;
// CMPB 16; U
CCP1RB = 0x10U;
```
![](example03.png)

### Example 04 — PWM using DMA

* Duty -> 10%, 20%, 30%, 40%, 50%, 60%, 70%, 80%, 90%, 100%


![](example04.png)

The dsPIC33 PWM module supports DMA-driven duty cycle updates via the PG1DC register. Here's the concept:
```c++
uint16_t pwmData[10] = {900, 1800, 2700, 3600, 4500,
                        5400, 6300, 7200, 8100, 9000};
// 10%, 20%, 30%, 40%, 50%, 60%, 70%, 80%, 90%, 100%
```
The DMA is configured to transfer from this array into PG1DC on every PWM period end trigger (EOC (End of Cycle) event from PWM generator).     
Each PWM cycle, DMA loads the next duty cycle value automatically, CPU does nothing after setup.

**⊛ Key DMA settings in MCC Melody:**
* Source: `pwmData[]` array
* Destination: `PG1DC` (PWM Generator 1 Duty Cycle register)
* Trigger: PWM Generator EOC (End of Cycle)
* Transfer mode: One-shot (Normal) 
* For repeating pattern → set to Circular/Ping-Pong mode

**for one cycle**
```c++
// In MCC Melody generated code, you'll configure DMA channel
// Then in main.c:

uint16_t pwmData[10] = {900, 1800, 2700, 3600, 4500,
                        5400, 6300, 7200, 8100, 9000};
                // 10%, 20%, 30%, 40%, 50%, 60%, 70%, 80%, 90%, 100%

```

**repeating pattern**
```c++
uint16_t pwmData[10] = {900, 1800, 2700, 3600, 4500,
                        5400, 6300, 7200, 8100, 9000};


void SCCP1_PWM_Callback(void){
    IO_RD2_Toggle();
}


int main(void) {
    SYSTEM_Initialize();
    
    // Set source address before starting
    DMASRC0 = (uint16_t)&pwmData[0];
    // or
    // DMA_SourceAddressSet(DMA_CHANNEL_0, (uint16_t)&pwmData[0]);

    DMADST0 = 0x96C;                   // CCP1RBL -> CCP1RBL is the SCCP1 pulse width (duty) register at SFR address 0x96C.
    // or
    // DMA_DestinationAddressSet(DMA_CHANNEL_0, (uint16_t)&CCP1RB);

    DMACNT0 = 9;                       // 10 transfers
    
    DMA_ChannelEnable(DMA_CHANNEL_0);
    
    while(1) { }
}
```

To repeat
```c++
void DMA_Channel0_CallBack(void) {
    // All 10 transfers done — manually reset and re-arm
    DMASRC0 = (uint16_t)&pwmData[0];  // Reset source to array start
    DMACNT0 = 9;                       // Reset counter (0-indexed = 10 transfers)
    DMA_ChannelEnable(DMA_CHANNEL_0);  // Re-enable channel
}
```


Summry
```
## Clock Configuration
XTAL → PLL → FOSC = 180MHz → FP = 90MHz
1 PWM Count = 1/90MHz = 11.11ns

## Formula
PWM Freq (Hz) = FP / MPER
Duty (%)      = PG1DC / MPER × 100

## Example 01 - 10kHz, 50%
## Example 02 - 10kHz, 30%
## Example 03 - 100kHz, 40%
## Example 04 - DMA Duty Cycle Sweep (10%→100%)
```
