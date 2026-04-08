/*
             LUFA Library
     Copyright (C) Dean Camera, 2021.

  dean [at] fourwalledcubicle [dot] com
           www.lufa-lib.org
*/

/*
  Copyright 2021  Dean Camera (dean [at] fourwalledcubicle [dot] com)

  Permission to use, copy, modify, distribute, and sell this
  software and its documentation for any purpose is hereby granted
  without fee, provided that the above copyright notice appear in
  all copies and that both that the copyright notice and this
  permission notice and warranty disclaimer appear in supporting
  documentation, and that the name of the author not be used in
  advertising or publicity pertaining to distribution of the
  software without specific, written prior permission.

  The author disclaims all warranties with regard to this
  software, including all implied warranties of merchantability
  and fitness.  In no event shall the author be liable for any
  special, indirect or consequential damages or any damages
  whatsoever resulting from loss of use, data or profits, whether
  in an action of contract, negligence or other tortious action,
  arising out of or in connection with the use or performance of
  this software.
*/

/** \file
 *
 *  Main source file for the Keyboard demo. This file contains the main tasks of
 *  the demo and is responsible for the initial application hardware configuration.
 */

#include "Keyboard.h"
#include "Dictionary.h"
#include <string.h>

/** Buffer to hold the previously generated Keyboard HID report, for comparison purposes inside the HID class driver. */
static uint8_t PrevKeyboardHIDReportBuffer[sizeof(USB_KeyboardReport_Data_t)];

/** LUFA HID Class driver interface configuration and state information. This structure is
 *  passed to all HID Class driver functions, so that multiple instances of the same class
 *  within a device can be differentiated from one another.
 */
USB_ClassInfo_HID_Device_t Keyboard_HID_Interface =
	{
		.Config =
			{
				.InterfaceNumber              = INTERFACE_ID_Keyboard,
				.ReportINEndpoint             =
					{
						.Address              = KEYBOARD_EPADDR,
						.Size                 = KEYBOARD_EPSIZE,
						.Banks                = 1,
					},
				.PrevReportINBuffer           = PrevKeyboardHIDReportBuffer,
				.PrevReportINBufferSize       = sizeof(PrevKeyboardHIDReportBuffer),
			},
	};


// Kevin Zone
// char keyDictionary(char input_char);
void muliKeyPress();

// #define INPUT "this is a test of how many key presses are lost when we don't wait to start typing"
	uint8_t keys[6] = { 0 };
int input_index = 0;
char input_char = 0;
uint8_t counter = 0;
uint8_t last_char = 0;
bool pull_next_key = false;
bool toggle = false;
bool connected = false;
bool configured = false;
bool host_reported = false;
bool control_requested = false;
bool frame_start = false;
bool ready = false;

void muliKeyPress()
{
	memset(keys, 0, sizeof(keys));
	uint8_t i = 0;
	while (INPUT[input_index] != 0x7 && input_index < strlen(INPUT)){
		keys[i] = keyDictionary(INPUT[input_index]);
		i += 1;
		input_index += 1;
	}
	input_index += 1;
}

void inputToKeys(int index){
	memset(keys, 0, sizeof(keys));
	if (input_index < strlen(INPUT)){
		input_char = INPUT[index];
		if (input_char == 0x7){
			input_index += 1;
			muliKeyPress();
			last_char = 0x7;
		} else {
			if (INPUT[index] == last_char || last_char == 0x7){
				keys[0] = 0;
				last_char = 0;
				return;
			} else {
				keys[0] = keyDictionary(INPUT[index]);
				input_index += 1;
				last_char = INPUT[index];
			}
		}
	} else {
		// input_index = 0;
	}
}

// char keyDictionary(char input_char){
// 	switch (input_char)
// 	{
// 	case 'a':
// 		return HID_KEYBOARD_SC_A;
// 		break;
// 	case 'b':
// 		return HID_KEYBOARD_SC_B;
// 		break;
// 	case 'c':
// 		return HID_KEYBOARD_SC_C;
// 		break;
// 	case 'd':
// 		return HID_KEYBOARD_SC_D;
// 		break;
// 	case 'e':
// 		return HID_KEYBOARD_SC_E;
// 		break;
// 	case 'f':
// 		return HID_KEYBOARD_SC_F;
// 		break;
// 	case 'g':
// 		return HID_KEYBOARD_SC_G;
// 		break;
// 	case 'h':
// 		return HID_KEYBOARD_SC_H;
// 		break;
// 	case 'i':
// 		return HID_KEYBOARD_SC_I;
// 		break;
// 	case 'j':
// 		return HID_KEYBOARD_SC_J;
// 		break;
// 	case 'k':
// 		return HID_KEYBOARD_SC_K;
// 		break;
// 	case 'l':
// 		return HID_KEYBOARD_SC_L;
// 		break;
// 	case 'm':
// 		return HID_KEYBOARD_SC_M;
// 		break;
// 	case 'n':
// 		return HID_KEYBOARD_SC_N;
// 		break;
// 	case 'o':
// 		return HID_KEYBOARD_SC_O;
// 		break;
// 	case 'p':
// 		return HID_KEYBOARD_SC_P;
// 		break;
// 	case 'q':
// 		return HID_KEYBOARD_SC_Q;
// 		break;
// 	case 'r':
// 		return HID_KEYBOARD_SC_R;
// 		break;
// 	case 's':
// 		return HID_KEYBOARD_SC_S;
// 		break;
// 	case 't':
// 		return HID_KEYBOARD_SC_T;
// 		break;
// 	case 'u':
// 		return HID_KEYBOARD_SC_U;
// 		break;
// 	case 'v':
// 		return HID_KEYBOARD_SC_V;
// 		break;
// 	case 'w':
// 		return HID_KEYBOARD_SC_W;
// 		break;
// 	case 'x':
// 		return HID_KEYBOARD_SC_X;
// 		break;
// 	case 'y':
// 		return HID_KEYBOARD_SC_Y;
// 		break;
// 	case 'z':
// 		return HID_KEYBOARD_SC_Z;
// 		break;

// 	default:
// 		return HID_KEYBOARD_SC_X;
// 		break;
// 	}	
// }

// End Kevin Zone

/** Main program entry point. This routine contains the overall program flow, including initial
 *  setup of all components and the main program loop.
 */
 int main(void)
{
	SetupHardware();

	// LEDs_SetAllLEDs(LEDMASK_USB_NOTREADY);
	GlobalInterruptEnable();

	for (;;)
	{
		if (host_reported && !ready){
			// delay to be completely sure the host is ready to accept key presses
			_delay_ms(300);
			ready = true;
		}
		
		if (ready && pull_next_key){
			inputToKeys(input_index);
			pull_next_key = false;
		}

		HID_Device_USBTask(&Keyboard_HID_Interface);
		USB_USBTask();
	}
}

/** Configures the board hardware and chip peripherals for the demo's functionality. */
void SetupHardware()
{
#if (ARCH == ARCH_AVR8)
	/* Disable watchdog if enabled by bootloader/fuses */
	MCUSR &= ~(1 << WDRF);
	wdt_disable();

	/* Disable clock division */
	clock_prescale_set(clock_div_1);
#elif (ARCH == ARCH_XMEGA)
	/* Start the PLL to multiply the 2MHz RC oscillator to 32MHz and switch the CPU core to run from it */
	XMEGACLK_StartPLL(CLOCK_SRC_INT_RC2MHZ, 2000000, F_CPU);
	XMEGACLK_SetCPUClockSource(CLOCK_SRC_PLL);

	/* Start the 32MHz internal RC oscillator and start the DFLL to increase it to 48MHz using the USB SOF as a reference */
	XMEGACLK_StartInternalOscillator(CLOCK_SRC_INT_RC32MHZ);
	XMEGACLK_StartDFLL(CLOCK_SRC_INT_RC32MHZ, DFLL_REF_INT_USBSOF, F_USB);

	PMIC.CTRL = PMIC_LOLVLEN_bm | PMIC_MEDLVLEN_bm | PMIC_HILVLEN_bm;
#endif

	/* Hardware Initialization */
	// Joystick_Init();
	// LEDs_Init();
	// Buttons_Init();
	USB_Init();
}

/** Event handler for the library USB Connection event. */
void EVENT_USB_Device_Connect(void)
{
	// LEDs_SetAllLEDs(LEDMASK_USB_ENUMERATING);
	connected = true;
}

/** Event handler for the library USB Disconnection event. */
void EVENT_USB_Device_Disconnect(void)
{
	// LEDs_SetAllLEDs(LEDMASK_USB_NOTREADY);
}

/** Event handler for the library USB Configuration Changed event. */
void EVENT_USB_Device_ConfigurationChanged(void)
{
	configured = true;
	bool ConfigSuccess = true;

	ConfigSuccess &= HID_Device_ConfigureEndpoints(&Keyboard_HID_Interface);

	USB_Device_EnableSOFEvents();

	// LEDs_SetAllLEDs(ConfigSuccess ? LEDMASK_USB_READY : LEDMASK_USB_ERROR);
	
}

/** Event handler for the library USB Control Request reception event. */
void EVENT_USB_Device_ControlRequest(void)
{
	HID_Device_ProcessControlRequest(&Keyboard_HID_Interface);
	control_requested = true;
}

/** Event handler for the USB device Start Of Frame event. */
void EVENT_USB_Device_StartOfFrame(void)
{
	HID_Device_MillisecondElapsed(&Keyboard_HID_Interface);
	frame_start = true;
}

/** HID class driver callback function for the creation of HID reports to the host.
 *
 *  \param[in]     HIDInterfaceInfo  Pointer to the HID class interface configuration structure being referenced
 *  \param[in,out] ReportID    Report ID requested by the host if non-zero, otherwise callback should set to the generated report ID
 *  \param[in]     ReportType  Type of the report to create, either HID_REPORT_ITEM_In or HID_REPORT_ITEM_Feature
 *  \param[out]    ReportData  Pointer to a buffer where the created report should be stored
 *  \param[out]    ReportSize  Number of bytes written in the report (or zero if no report is to be sent)
 *
 *  \return Boolean \c true to force the sending of the report, \c false to let the library determine if it needs to be sent
 */
bool CALLBACK_HID_Device_CreateHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                         uint8_t* const ReportID,
                                         const uint8_t ReportType,
                                         void* ReportData,
                                         uint16_t* const ReportSize)
{
	USB_KeyboardReport_Data_t* KeyboardReport = (USB_KeyboardReport_Data_t*)ReportData;

	// uint8_t JoyStatus_LCL    = Joystick_GetStatus();
	// uint8_t ButtonStatus_LCL = Buttons_GetStatus();

	// uint8_t UsedKeyCodes = 0;

	// if (JoyStatus_LCL & JOY_UP)
	// if (counter == 0)
	// {
	// 	KeyboardReport->KeyCode[UsedKeyCodes++] = HID_KEYBOARD_SC_A;
	// }else{
	// 	// KeyboardReport->KeyCode[UsedKeyCodes++] = HID_KEYBOARD_SC_B;
	// }

	for (size_t i = 0; i < 6; i++){
		KeyboardReport->KeyCode[i] = keys[i];
	}
	// if (!ready)
	// {
	// 	KeyboardReport->KeyCode[0] = toggle ? 0 : HID_KEYBOARD_SC_ESCAPE;
	// 	toggle = !toggle;
	// }
	// connected && configured && host_reported && control_requested;
	if (!connected)
	{
		KeyboardReport->KeyCode[0] = toggle ? 0 : HID_KEYBOARD_SC_X;
		
	}
	else if (!configured)
	{
		KeyboardReport->KeyCode[0] = toggle ? 0 : HID_KEYBOARD_SC_C;
		
	}
	else if (!control_requested)
	{
		KeyboardReport->KeyCode[0] = toggle ? 0 : HID_KEYBOARD_SC_Q;
		
	}
	else if (!host_reported)
	{
		KeyboardReport->KeyCode[0] = toggle ? 0 : HID_KEYBOARD_SC_H;
		
	}
	toggle = !toggle;
	pull_next_key = true;

	// else if (JoyStatus_LCL & JOY_DOWN)
	//   KeyboardReport->KeyCode[UsedKeyCodes++] = HID_KEYBOARD_SC_B;

	// if (JoyStatus_LCL & JOY_LEFT)
	//   KeyboardReport->KeyCode[UsedKeyCodes++] = HID_KEYBOARD_SC_C;
	// else if (JoyStatus_LCL & JOY_RIGHT)
	//   KeyboardReport->KeyCode[UsedKeyCodes++] = HID_KEYBOARD_SC_D;

	// if (JoyStatus_LCL & JOY_PRESS)
	//   KeyboardReport->KeyCode[UsedKeyCodes++] = HID_KEYBOARD_SC_E;

	// if (ButtonStatus_LCL & BUTTONS_BUTTON1)
	//   KeyboardReport->KeyCode[UsedKeyCodes++] = HID_KEYBOARD_SC_F;

	// if (UsedKeyCodes)
	//   KeyboardReport->Modifier = HID_KEYBOARD_MODIFIER_LEFTSHIFT;

	*ReportSize = sizeof(USB_KeyboardReport_Data_t);
	return true;
}

/** HID class driver callback function for the processing of HID reports from the host.
 *
 *  \param[in] HIDInterfaceInfo  Pointer to the HID class interface configuration structure being referenced
 *  \param[in] ReportID    Report ID of the received report from the host
 *  \param[in] ReportType  The type of report that the host has sent, either HID_REPORT_ITEM_Out or HID_REPORT_ITEM_Feature
 *  \param[in] ReportData  Pointer to a buffer where the received report has been stored
 *  \param[in] ReportSize  Size in bytes of the received HID report
 */
void CALLBACK_HID_Device_ProcessHIDReport(USB_ClassInfo_HID_Device_t* const HIDInterfaceInfo,
                                          const uint8_t ReportID,
                                          const uint8_t ReportType,
                                          const void* ReportData,
                                          const uint16_t ReportSize)
{
	// uint8_t  LEDMask   = LEDS_NO_LEDS;
	// uint8_t* LEDReport = (uint8_t*)ReportData;

	// if (*LEDReport & HID_KEYBOARD_LED_NUMLOCK)
	//   LEDMask |= LEDS_LED1;

	// if (*LEDReport & HID_KEYBOARD_LED_CAPSLOCK)
	//   LEDMask |= LEDS_LED3;

	// if (*LEDReport & HID_KEYBOARD_LED_SCROLLLOCK)
	//   LEDMask |= LEDS_LED4;

	// LEDs_SetAllLEDs(LEDMask);
	host_reported = true;
}

