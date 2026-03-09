#include <stringToSevenSegmentDisplay.h>

// Pin connected to ST_CP of 74HC595
int latchPin = 8;
// Pin connected to SH_CP of 74HC595
int clockPin = 12;
// Pin connected to DS of 74HC595
int dataPin = 11;

// for incoming serial data
byte incomingByte = 0;
char incomingChar[2];

stringToSevenSegmentDisplay stringToSevenSegmentDisplay(latchPin, clockPin, dataPin);

void setup() {
	pinMode(LED_BUILTIN, OUTPUT);
	Serial.begin(9600);

	// function that blinks all segments
	blinkAll(2,500);

	incomingChar[0] = 0;
	incomingChar[1] = '\0';
}

void output(String str, bool autoLatch = true) {
	if(autoLatch) {
		stringToSevenSegmentDisplay.stringToSegments(str);
	}else{
		stringToSevenSegmentDisplay.stringToSegments(str, false);
	}
	if(str.length() > 1) {
		Serial.println(str);
	}else{
		Serial.print(str);
	}
}

void blinkAll(int n, int duration) {
	for(int x = 0; x < n; x++) {
		output("      ");
		digitalWrite(LED_BUILTIN, LOW);
		delay(duration);
		output("8.8.8.8.8.8.");
		digitalWrite(LED_BUILTIN, HIGH);
		delay(duration);
	}
	output("      ");
	digitalWrite(LED_BUILTIN, LOW);
	delay(duration);
}

void loop() {
	if (Serial.available() > 0) {
		// read the incoming byte:
		incomingByte = Serial.read();
		incomingChar[0] = incomingByte;

		// say what you got:
		output(String(incomingChar));
	}
}
