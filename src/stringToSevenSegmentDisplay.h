#ifndef stringToSevenSegmentDisplay_h
#define stringToSevenSegmentDisplay_h

#include <Arduino.h>

#ifndef REVERSE_STRINGS
#define REVERSE_STRINGS 0
#endif

class stringToSevenSegmentDisplay
{
	public:
		stringToSevenSegmentDisplay(int latchPin, int clockPin, int dataPin);
		void stringToSegments(String inputString, bool autoLatch = true);
		byte getSegmentCode(byte segment);
		byte getCharCode(byte inChar);
	private:
		int _latchPin;
		int _clockPin;
		int _dataPin;
};

#endif
