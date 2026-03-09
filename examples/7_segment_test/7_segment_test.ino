/*
 * 7-Segment Display Library Test Example
 * ======================================
 * 6-digit display demo with scrolling + scroll-out effect
 * and clock simulation (seconds counting up to 59)
 */

#include <stringToSevenSegmentDisplay.h>

// Pin definitions for 74HC595
const int latchPin = 8;
const int clockPin = 12;
const int dataPin  = 11;

stringToSevenSegmentDisplay disp(latchPin, clockPin, dataPin);

// Clear display completely (exactly 6 spaces)
void clearDisplay() {
	disp.stringToSegments("      ");
}

// Blink all segments n times
void blinkAll(int n, int duration) {
	for(int x = 0; x < n; x++) {
		clearDisplay();
		digitalWrite(LED_BUILTIN, LOW);
		delay(duration);
		disp.stringToSegments("8.8.8.8.8.8.");
		digitalWrite(LED_BUILTIN, HIGH);
		delay(duration);
	}
	clearDisplay();
	digitalWrite(LED_BUILTIN, LOW);
}

// Show single character (scrolling style)
void showChar(char c, unsigned long delayMs = 650) {
	disp.stringToSegments(String(c));
	Serial.print(" -> ");
	Serial.println(c);
	delay(delayMs);
}

// Show full text (max 6 chars)
void display(String text, unsigned long delayMs = 1800) {
	disp.stringToSegments(text);
	Serial.println(" -> " + text);
	delay(delayMs);
}

// Scroll text completely out of the display (6 spaces quickly)
void scrollOut() {
	for(int i = 0; i < 6; i++) {
		disp.stringToSegments(" ");
		delay(85);
	}
}

// Show 6-character title with a brief blink effect
void showTitle(String title, unsigned long delayMs = 2400) {
	while(title.length() < 6) title += " ";
	if(title.length() > 6) title = title.substring(0, 6);

	Serial.println(" -> [" + title + "]");

	// Brief blink: show, blank, show again
	disp.stringToSegments(title);
	delay(420);
	clearDisplay();
	delay(160);
	disp.stringToSegments(title);

	// Hold for remaining time (guard against underflow)
	if(delayMs > 1160) {
		delay(delayMs - 1160);
	}
}

void setup() {
	pinMode(LED_BUILTIN, OUTPUT);
	Serial.begin(9600);

	Serial.println(F("6-Digit 7-Segment Test started"));
	Serial.println(F("============================="));

	blinkAll(2, 500);
	clearDisplay();
	delay(800);
}

void loop() {
	Serial.println(F("\n=== HELLO WORLD ==="));
	String msg = "HELLO WORLD!";
	for(unsigned int i = 0; i < msg.length(); i++) {
		showChar(msg.charAt(i));
	}
	delay(1000);
	scrollOut();

	Serial.println(F("\n=== NUMBERS 0-9 ==="));
	for(char c = '0'; c <= '9'; c++) {
		showChar(c);
	}
	scrollOut();

	Serial.println(F("\n=== LETTERS A-Z ==="));
	for(char c = 'A'; c <= 'Z'; c++) {
		showChar(c, 550);
	}
	scrollOut();

	Serial.println(F("\n=== DECIMALS & PI & TEMP ==="));
	showTitle("DECIM ");
	display("12.34.56", 2200);
	showTitle("  PI  ");
	display("3.14159", 2200);
	showTitle(" TEMP ");
	display(" 42" + String((char)176) + "C ", 2200);  // 176 = ° (degree symbol)
	clearDisplay();

	// Clock simulation — uses separate variables so you can build a real clock from this
	Serial.println(F("\n=== CLOCK SIMULATION ==="));
	showTitle("CLOCK ");
	clearDisplay();
	int hours   = 14;
	int minutes = 32;
	int seconds = 54;
	while(seconds <= 59) {
		String hh = (hours   < 10 ? "0" : "") + String(hours);
		String mm = (minutes < 10 ? "0" : "") + String(minutes);
		String ss = (seconds < 10 ? "0" : "") + String(seconds);

		// Decimal points act as colon separators: "14.32." -> 14:32:
		String timeStr;
		if(seconds % 2 == 0) {
			timeStr = hh + mm + ss;
		} else {
			timeStr = hh + "." + mm + "." + ss;
		}
		disp.stringToSegments(timeStr);
		Serial.println(" -> " + timeStr);
		delay(1000);

		seconds++;
	}
	clearDisplay();
	delay(100);

	Serial.println(F("\n=== SPECIAL CHARACTERS ==="));
	showTitle("SYMBOL");
	display(" .':|!? ", 2200);
	display("=-_'[]", 2200);
	display("42aeBD", 2200);
	clearDisplay();

	// Manual latch: buffer multiple writes, then show at once
	Serial.println(F("\n=== ADVANCED MANUAL LATCH ==="));
	showTitle("MANUAL");
	digitalWrite(latchPin, 0);
	disp.stringToSegments("TEST", false);
	delay(1000);
	disp.stringToSegments("42", false);
	digitalWrite(latchPin, 1);  // latch now, display updates to "TEST42"
	delay(2800);
	scrollOut();

	delay(2000);
}
