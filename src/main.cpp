#include <Arduino.h>
#include <LiquidCrystal.h>
#include <Keypad.h>

/* =========================================================
 *                      USER SETTINGS
 * ========================================================= */

// Password
#define PASSWORD        "1234"
#define PASSWORD_LENGTH 4

// Relay logic
#define RELAY_ACTIVE_HIGH true

// Relay unlock time
#define UNLOCK_TIME_MS 5000UL

// Wrong password buzzer time
#define WRONG_PASSWORD_TIME_MS 3000UL

// Timeout for incomplete password
#define INPUT_TIMEOUT_MS 5000UL

// Short beep when any key is pressed
#define KEY_BEEP_TIME_MS 60UL

// Successful password:
// Number of beeps
#define SUCCESS_BEEP_COUNT 3

// Duration of each success beep
#define SUCCESS_BEEP_ON_MS 150UL

// Delay between success beeps
#define SUCCESS_BEEP_OFF_MS 150UL

// Long press duration for key A
#define A_LONG_PRESS_MS 1000UL

// Delay after wrong password before accepting new input
#define WRONG_LOCKOUT_MS 3000UL

/* =========================================================
 *                         PINOUT
 * ========================================================= */

// LCD:
// RS = A0
// RW = GND
// E  = A1
// D4 = A2
// D5 = A3
// D6 = A4
// D7 = A5
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

// Keypad rows
byte rowPins[4] = {5, 4, 3, 2};

// Keypad columns
byte colPins[4] = {9, 8, 7, 6};

char keys[4][4] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);

// Buzzer
#define BUZZER_PIN 10

// LEDs
#define GREEN_LED 11
#define RED_LED   12

// Door relay
#define RELAY_PIN 13

/* =========================================================
 *                    INTERNAL VARIABLES
 * ========================================================= */

char enteredPassword[PASSWORD_LENGTH + 1];

byte enteredLength = 0;

unsigned long lastKeyTime = 0;

bool doorUnlocked = false;

unsigned long relayStartTime = 0;

/* =========================================================
 *                       RELAY CONTROL
 * ========================================================= */

void setRelay(bool state)
{
  if(RELAY_ACTIVE_HIGH) { digitalWrite(RELAY_PIN, state ? HIGH : LOW); }
  else { digitalWrite(RELAY_PIN, state ? LOW : HIGH); }
}

/* =========================================================
 *                         BUZZER
 * ========================================================= */

void beep(unsigned int duration)
{
  digitalWrite(BUZZER_PIN, HIGH);
  delay(duration);
  digitalWrite(BUZZER_PIN, LOW);
}

/* =========================================================
 *                    SUCCESS BEEP SEQUENCE
 * ========================================================= */

void successBeep()
{
  for(byte i = 0; i < SUCCESS_BEEP_COUNT; i++)
  {
    beep(SUCCESS_BEEP_ON_MS);

    if(i < SUCCESS_BEEP_COUNT - 1) { delay(SUCCESS_BEEP_OFF_MS); }
  }
}

/* =========================================================
 *                     CLEAR PASSWORD
 * ========================================================= */

void clearPassword()
{
  enteredLength      = 0;
  enteredPassword[0] = '\0';

  lcd.setCursor(0, 1);
  lcd.print("                ");

  lcd.setCursor(0, 1);
}

/* =========================================================
 *                  REMOVE LAST DIGIT
 * ========================================================= */

void removeLastDigit()
{
  if(enteredLength > 0)
  {
    enteredLength--;

    enteredPassword[enteredLength] = '\0';

    lcd.setCursor(enteredLength, 1);
    lcd.print(' ');
    lcd.setCursor(enteredLength, 1);
  }
}

/* =========================================================
 *                  DISPLAY PASSWORD
 * ========================================================= */

void displayPassword()
{
  lcd.setCursor(0, 1);

  for(byte i = 0; i < enteredLength; i++) { lcd.print('*'); }

  lcd.setCursor(enteredLength, 1);
}

/* =========================================================
 *                    CHECK PASSWORD
 * ========================================================= */

bool checkPassword()
{
  enteredPassword[enteredLength] = '\0';

  if(enteredLength != PASSWORD_LENGTH) { return false; }

  return strcmp(enteredPassword, PASSWORD) == 0;
}

/* =========================================================
 *                     WRONG PASSWORD
 * ========================================================= */

void wrongPassword()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Wrong Password!");

  digitalWrite(RED_LED, HIGH);

  // Long error beep
  digitalWrite(BUZZER_PIN, HIGH);
  delay(WRONG_PASSWORD_TIME_MS);
  digitalWrite(BUZZER_PIN, LOW);

  digitalWrite(RED_LED, LOW);

  delay(WRONG_LOCKOUT_MS);

  clearPassword();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");
}

/* =========================================================
 *                     CORRECT PASSWORD
 * ========================================================= */

void correctPassword()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Access Granted");

  // Green LED ON
  digitalWrite(GREEN_LED, HIGH);

  // Success beep sequence
  successBeep();

  // Unlock door
  setRelay(true);

  doorUnlocked   = true;
  relayStartTime = millis();

  lcd.setCursor(0, 1);
  lcd.print("Door Unlocked");
}

/* =========================================================
 *                      LOCK DOOR
 * ========================================================= */

void lockDoor()
{
  setRelay(false);

  doorUnlocked = false;

  digitalWrite(GREEN_LED, LOW);

  clearPassword();

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");
}

/* =========================================================
 *                          SETUP
 * ========================================================= */

void setup()
{
  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  // Make sure relay starts OFF
  setRelay(false);

  lcd.begin(16, 2);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Enter Password:");

  clearPassword();
}

/* =========================================================
 *                           LOOP
 * ========================================================= */

void loop()
{
  /*
   * -------------------------------------------------------
   * Automatically lock the door after UNLOCK_TIME_MS
   * -------------------------------------------------------
   */
  if(doorUnlocked)
  {
    if(millis() - relayStartTime >= UNLOCK_TIME_MS) { lockDoor(); }

    return;
  }

  /*
   * -------------------------------------------------------
   * Password input timeout
   * -------------------------------------------------------
   */
  if(enteredLength > 0)
  {
    if(millis() - lastKeyTime >= INPUT_TIMEOUT_MS)
    {
      clearPassword();

      lcd.setCursor(0, 0);
      lcd.print("Enter Password:");
    }
  }

  /*
   * -------------------------------------------------------
   * Read keypad
   * -------------------------------------------------------
   */
  char key = keypad.getKey();

  if(!key) { return; }

  /*
   * -------------------------------------------------------
   * Any key pressed -> short beep
   * -------------------------------------------------------
   */
  beep(KEY_BEEP_TIME_MS);

  lastKeyTime = millis();

  /*
   * -------------------------------------------------------
   * Key A
   *
   * Short press  -> delete one digit
   * Long press   -> delete entire password
   * -------------------------------------------------------
   */
  if(key == 'A')
  {
    // unsigned long pressStart = millis();

    /*
     * If it wasn't held long enough,
     * remove only the last digit.
     */

    // removeLastDigit();

    clearPassword();

    return;
  }

  /*
   * -------------------------------------------------------
   * Numeric keys
   * -------------------------------------------------------
   */
  if(key >= '0' && key <= '9')
  {
    if(enteredLength < PASSWORD_LENGTH)
    {
      enteredPassword[enteredLength] = key;
      enteredLength++;

      enteredPassword[enteredLength] = '\0';

      displayPassword();

      /*
       * Check password only after required number
       * of digits has been entered.
       */

      if(enteredLength == PASSWORD_LENGTH)
      {
        if(checkPassword()) { correctPassword(); }
        else { wrongPassword(); }
      }
    }

    return;
  }

  /*
   * -------------------------------------------------------
   * Other keys:
   *
   * B, C, D and *
   *
   * Currently unused.
   * -------------------------------------------------------
   */

  // Do nothing
}
