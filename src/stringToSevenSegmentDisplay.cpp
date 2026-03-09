#include "Arduino.h"
#include "stringToSevenSegmentDisplay.h"

stringToSevenSegmentDisplay::stringToSevenSegmentDisplay(int latchPin, int clockPin, int dataPin) {
	pinMode(latchPin, OUTPUT);
	pinMode(clockPin, OUTPUT);
	pinMode(dataPin, OUTPUT);

	_latchPin = latchPin;
	_clockPin = clockPin;
	_dataPin = dataPin;
}

byte stringToSevenSegmentDisplay::getSegmentCode(byte segment) {
	// Segments:
	//    _____
	//  _|__A__|_
	// | |     | |
	// |F|     |B|
	// |_|_____|_|
	//  _|__G__|_
	// | |     | |
	// |E|     |C|
	// |_|_____|_|  _
	//   |__D__|   |P|

	byte segmentCode = 0;

	switch(segment) {
		case 'A':
			segmentCode = 0x01; // 00000001
			break;
		case 'B':
			segmentCode = 0x02; // 00000010
			break;
		case 'C':
			segmentCode = 0x04; // 00000100
			break;
		case 'D':
			segmentCode = 0x08; // 00001000
			break;
		case 'E':
			segmentCode = 0x10; // 00010000
			break;
		case 'F':
			segmentCode = 0x20; // 00100000
			break;
		case 'G':
			segmentCode = 0x40; // 01000000
			break;
		case 'P':
			segmentCode = 0x80; // 10000000
			break;
		default:
			segmentCode = 0;
			break;
	}

	return segmentCode;
}

byte stringToSevenSegmentDisplay::getCharCode(byte inChar) {

	byte charCode = 0;

	switch(inChar) {

		// 7 segment character hex codes
		// =-_°"'[]
		case '=':
			charCode = 0x48;
			break;
		case '-':
			charCode = 0x40;
			break;
		case '_':
			charCode = 0x08;
			break;

		// ° = ASCII 176
		case 176:
			charCode = 0x63;
			break;
		case '"':
			charCode = 0x22;
			break;

		// ' = ASCII 39
		case '\'':
			charCode = 0x20;
			break;
		case '[':
		case '(':
		case '{':
			charCode = 0x39;
			break;
		case ']':
		case ')':
		case '}':
			charCode = 0x0F;
			break;
		case '/':
			charCode = 0x52;
			break;
		case '\\':
			charCode = 0x64;
			break;
		case '<':
			charCode = 0x58;
			break;
		case '>':
			charCode = 0x4C;
			break;
		case '^':
			charCode = 0x23;
			break;
		case '.':
		case ',':
			charCode = 0x80;
			break;
		case ':':
		case ';':
			charCode = 0x84;
			break;
		case '|':
			charCode = 0x10;
			break;
		case '!':
			charCode = 0x82;
			break;
		case '?':
			charCode = 0xD3;
			break;

		// numbers
		case '0':
			charCode = 0x3F;
			break;
		case '1':
			charCode = 0x06;
			break;
		case '2':
			charCode = 0x5B;
			break;
		case '3':
			charCode = 0x4F;
			break;
		case '4':
			charCode = 0x66;
			break;
		case '5':
			charCode = 0x6D;
			break;
		case '6':
			charCode = 0x7D;
			break;
		case '7':
			charCode = 0x07;
			break;
		case '8':
			charCode = 0x7F;
			break;
		case '9':
			charCode = 0x6F;
			break;
		case 'A':
		case 'a':
		case '@':
			charCode = 0x77;
			break;
		case 'B':
		case 'b':
			charCode = 0x7C;
			break;
		case 'C':
		case 'c':
			charCode = 0x39;
			break;
		case 'D':
		case 'd':
			charCode = 0x5E;
			break;
		case 'E':
		case 'e':
			charCode = 0x79;
			break;
		case 'F':
		case 'f':
			charCode = 0x71;
			break;

		// some more letters
		case 'G':
		case 'g':
			charCode = 0x3D;
			break;
		case 'H':
		case 'h':
			charCode = 0x74;
			break;
		case 'I':
		case 'i':
			charCode = 0x30;
			break;
		case 'J':
		case 'j':
			charCode = 0x1E;
			break;
		case 'K':
		case 'k':
			charCode = 0x70;
			break;
		case 'L':
		case 'l':
			charCode = 0x38;
			break;
		case 'M':
		case 'm':
			charCode = 0x37;
			break;
		case 'N':
		case 'n':
			charCode = 0x54;
			break;
		case 'O':
		case 'o':
			charCode = 0x5C;
			break;
		case 'P':
		case 'p':
			charCode = 0x73;
			break;
		case 'Q':
		case 'q':
			charCode = 0x6F;
			break;
		case 'R':
		case 'r':
			charCode = 0x50;
			break;
		case 'S':
		case 's':
			charCode = 0x6D;
			break;
		case 'T':
		case 't':
			charCode = 0x78;
			break;
		case 'U':
		case 'u':
			charCode = 0x3E;
			break;
		case 'V':
		case 'v':
			charCode = 0x1C;
			break;
		case 'W':
		case 'w':
			charCode = 0x3E;
			break;
		case 'X':
		case 'x':
			charCode = 0x76;
			break;
		case 'Y':
		case 'y':
			charCode = 0x6E;
			break;
		case 'Z':
		case 'z':
			charCode = 0x5B;
			break;

		default:
			charCode = 0;
			break;
	}

	return charCode;
}

void stringToSevenSegmentDisplay::stringToSegments(String inputString, bool autoLatch) {
	if(autoLatch) {
		// ground latchPin and hold low for as long as transmitting
		digitalWrite(_latchPin, 0);
	}

	unsigned int currentPosition = 0;
	char currentChar = 'X';
	char nextChar = 'X';
	byte outputByte = 0x00;
	inputString.toUpperCase();

#if REVERSE_STRINGS
	String reverseString = "";
	unsigned int reversePosition = inputString.length();
	while(reversePosition > 0) {
		reverseString += inputString.charAt(reversePosition - 1);
		reversePosition--;
	}
	inputString = reverseString;
#endif

	while(currentPosition < inputString.length()) { // length starts with 1
		currentChar = inputString.charAt(currentPosition);
		if(getCharCode(currentChar) == 0 && currentChar != ' ') {
			currentChar = '_';
		}
		outputByte = getCharCode(currentChar);

		// if next char is a dot add it to current char and currentPosition++
		// if current char is a dot do not add next dot
		// if loop is at last char from string do nothing
		//                       this starts with 0 and length starts with 1
#if !REVERSE_STRINGS
		if(currentChar != '.' && currentPosition < (inputString.length() - 1)) {
			// 4.2.
			// |+|+
			nextChar = inputString.charAt(currentPosition + 1);
			if(nextChar == '.') {
				outputByte = outputByte + getCharCode(nextChar);
				currentPosition++;
			}
		}
#else
		if(currentChar == '.' && currentPosition < (inputString.length() - 1)) {
			// .2.4
			// |+|+
			nextChar = inputString.charAt(currentPosition + 1);
			if(nextChar != '.') {
				outputByte = outputByte + getCharCode(nextChar);
				currentPosition++;
			}
		}
#endif

		shiftOut(_dataPin, _clockPin, MSBFIRST, outputByte);

		currentPosition++;
	}

	if(autoLatch) {
		// return the latch pin high to signal chip that it
		// no longer needs to listen for information
		digitalWrite(_latchPin, 1);
	}
}
