#include <OneWire.h>
#include <DallasTemperature.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h> 
#include <Keypad.h>
#include <Preferences.h>
#include "BluetoothSerial.h"

// Конфигурация клавиатуры
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {13, 14, 25, 27};
byte colPins[COLS] = {33, 32, 18, 19};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Определения пинов
const int upperSensorPin = 17; // Горизонтальный магнитный датчик (Вверхний)
const int lowerSensorPin = 16; // Горизонтальный магнитный датчик (Нижний)
const int PumpPin = 26; // Пин управления насосом
const int temperatureSensorPin = 4; // Пин для датчиков температуры DS18B20

LiquidCrystal_I2C lcd(0x27, 20, 4); // Настройка LCD
Preferences preferences;
// Настройка датчика температуры
OneWire oneWire(temperatureSensorPin);
DallasTemperature sensors(&oneWire);

RTC_DS3231 rtc; // Настройка RTC

BluetoothSerial ESP_BT; // Объект для Bluetooth

// Переменные для состояний датчиков и управления насосом
bool upperSensorState = false; // Состояние верхнего датчика
bool lowerSensorState = true; // Состояние нижнего датчика (по умолчанию включено)
bool PumpOn = false; // Состояние насоса (выключен)

DateTime PumpOnTime; // Переменная для хранения времени включения насоса

// Переменные для хранения текущей даты и времени
int year = 0;
int month = 0;
int day = 0;
int hour = 0;
int minute = 0;
String yearInput = ""; // Ввод года
String monthInput = ""; // Ввод месяца
String dayInput = ""; // Ввод дня
String hourInput = ""; // Ввод часа
String minuteInput = ""; // Ввод минут
bool isPumpOnSchedule = false; // Флаг указывает, проведена проверка условий включения насоса 
bool isPumpOnTemperature = false; // Флаг указывает, пройдена проверка температуры
bool PumpOnFirstTime = false; // Флаг первого включения насоса
bool EMERGENCY = false; // Флаг обозначения режима EMERGENCY_MODE
int PumpOnYear, PumpOnMonth, PumpOnDay, PumpOnHour, PumpOnMinute, PumpOnSecond; // Переменные для хранения времени включения насоса

const int MAX_ENTRIES = 100; // Массивы для хранения введенных пользователем дат и времени
int storedYears[MAX_ENTRIES];
int storedMonths[MAX_ENTRIES];
int storedDays[MAX_ENTRIES];
int storedHours[MAX_ENTRIES];
int storedMinutes[MAX_ENTRIES];
int timeCount = 0; // Счетчик введенных значений

enum InputState { // Перечисление переменных для состояний ввода
  Year, // Ввод года
  Month, // Ввод месяца
  Day, // Ввод дняг
  Hour, // Ввод часа
  Minute, // Ввод минут
  DateTimeSet, // Установка даты и времени
  DisplayingEntries, // Отображение введенных значений
  WaitingForMatch // Ожидание совпадения
};
InputState inputState = InputState::Year; // Изначальное состояние ввода - ввод года

// Функция для получения температуры воды
float getWaterTemperature() {  
  sensors.requestTemperaturesByIndex(0); // Запрос температуры от датчика отвечающего за температуру воды
  return sensors.getTempCByIndex(0); // Возвращение значений температуры в градусах Цельсия
}

// Функция для получения температуры воздуха
float getAmbientTemperature() { 
  sensors.requestTemperaturesByIndex(1); // Запрос температуры от датчика, отвечающего за температуру воздуха
  return sensors.getTempCByIndex(1); // Возвращаем значение температуры в градусах Цельсия
}

// Функция для получения состояния верхнего датчика
bool getUpperSensorState() {  
    return digitalRead(upperSensorPin); // Чтение состояния верхнего датчика
}

// Функция для получения состояния нижнего датчика
bool getLowerSensorState() { 
    return digitalRead(lowerSensorPin); // Чтение состояния нижнего датчика
}

// Функция для формирования и отправки строки данных по Bluetooth
void sendDataString() {
  // Определение статуса насоса
  String status = (PumpOn) ? "Включен" : "Выключен";

  // Форматирование времени работы насоса, если доступно
  String pumpTime = (PumpOnFirstTime) ?
                    ("Время_вкл: " + String(PumpOnYear) + "-" + String(PumpOnMonth) + "-" +
                    String(PumpOnDay) + " " + String(PumpOnHour) + ":" +
                    String(PumpOnMinute) + ":" + String(PumpOnSecond)) :
                    "Время_вкл: ";  

  // Проверка режима EMERGENCY_MODE
  String emergencyMode = (EMERGENCY) ? "Режим: EMERGENCY" : "Режим: Waiting";

 // Формирование строки данных с температурой, временем, режимом и статусом
  String dataString = String(getWaterTemperature(), 1) + "°C" + "," +
                String(getAmbientTemperature(), 1) + "°C" + "," +
                pumpTime + "," +
                emergencyMode + "," + status + "," "Расписание включения:" + ".";

  for (int i = 0; i <= timeCount; i++) {
    dataString += String(storedYears[i]) + "-";
    dataString += String(storedMonths[i]) + "-";
    dataString += String(storedDays[i]) + " ";
    dataString += String(storedHours[i]) + ":";
    dataString += String(storedMinutes[i]) + '.';
  }
  Serial.println(dataString);
  // Отправка строки данных по Bluetooth
  ESP_BT.println(dataString);
}
void sendDataStringError() {
  // Определение статуса насоса
  String status = "Неверное состояние датчиков.";

  // Форматирование времени работы насоса, если доступно
  String pumpTime = (PumpOnFirstTime) ?
                    ("Время_вкл: " + String(PumpOnYear) + "-" + String(PumpOnMonth) + "-" +
                    String(PumpOnDay) + " " + String(PumpOnHour) + ":" +
                    String(PumpOnMinute) + ":" + String(PumpOnSecond)) :
                    "Время_вкл: ";  

  // Проверка режима EMERGENCY_MODE
  String emergencyMode = "Ошибка";

 // Формирование строки данных с температурой, временем, режимом и статусом
  String dataString = String(getWaterTemperature(), 1) + "°C" + "," +
                String(getAmbientTemperature(), 1) + "°C" + "," +
                pumpTime + "," +
                emergencyMode + "," + status + "," "Расписание включения:" + ".";

  for (int i = 0; i <= timeCount; i++) {
    dataString += String(storedYears[i]) + "-";
    dataString += String(storedMonths[i]) + "-";
    dataString += String(storedDays[i]) + " ";
    dataString += String(storedHours[i]) + ":";
    dataString += String(storedMinutes[i]) + '.';
  }
  Serial.println(dataString);
  // Отправка строки данных по Bluetooth
  ESP_BT.println(dataString);
}

// Функция для отображения сохраненных записей расписания на экране LCD
void displayEntries() {
  lcd.clear(); // Очищаем экран LCD
  lcd.setCursor(0, 0); // Устанавливаем курсор в верхний левый угол экрана
  lcd.print("DATA: "); // Выводим заголовок "DATA:"
  // Вывод каждой записи из массива
  for (int i = 0; i <= timeCount; i++) {
    lcd.setCursor(4, 1 + i); // Устанавливаем курсор на следующую строку
    // Выводим год, месяц, число, час и минуту для текущей записи
    lcd.print(storedYears[i]);
    lcd.print("-");
    lcd.print(storedMonths[i]);
    lcd.print("-");
    lcd.print(storedDays[i]);
    lcd.print(" ");
    lcd.print(storedHours[i]);
    lcd.print(":");
    lcd.print(storedMinutes[i]);
  }
}

// Функция аварийного режима
void EMERGENCY_MODE() { 
  EMERGENCY = true;  // Установка флага включение режима 
  while (true) { // Бесконечный цикл до нажатия клавиши '*'
    float waterTemperature = getWaterTemperature(); // Получение температуры воды
    float ambientTemperature = getAmbientTemperature(); // Получение окружающей температуры
    lcd.setCursor(0, 0); // Установка курсора в позицию (0, 0) на LCD
    lcd.print("Water Temp: "); // Вывод текста "Water Temp: "
    lcd.print(getWaterTemperature()); // Вывод измеренной температуры воды
    lcd.setCursor(0, 1); // Установка курсора в позицию (0, 1) на LCD
    lcd.print("Ambient Temp: "); // Вывод текста "Ambient Temp: "
    lcd.print(getAmbientTemperature()); // Вывод измеренной окружающей температуры
    lcd.setCursor(0, 3); // Установка курсора в позицию (0, 3) на LCD
    lcd.print("Mode: EMERGENCY"); // Вывод текста EMERGENCY
    sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
    // Проверка состояния верхнего датчика и включение насоса при необходимости
    if (getUpperSensorState() && !PumpOn && !getLowerSensorState()) {
      // Проверка температуры перед включением насоса
      digitalWrite(PumpPin, HIGH); // Включение насоса
      PumpOn = true; // Установка флага включенного насоса
      PumpOnFirstTime = true; // Установка флага первого включения насоса 
      PumpOnTime = rtc.now(); // Получение даты и времени включения насоса
      PumpOnYear = PumpOnTime.year();
      PumpOnMonth = PumpOnTime.month(); 
      PumpOnDay = PumpOnTime.day(); 
      PumpOnHour = PumpOnTime.hour(); 
      PumpOnMinute = PumpOnTime.minute();
      PumpOnSecond = PumpOnTime.second(); 
      lcd.setCursor(0, 2); // Отображение даты и времени на LCD
      lcd.print(PumpOnTime.year());
      lcd.print("-");
      lcd.print(PumpOnTime.month());
      lcd.print("-");
      lcd.print(PumpOnTime.day());
      lcd.print(" ");
      lcd.print(PumpOnTime.hour());
      lcd.print(":");
      lcd.print(PumpOnTime.minute());
      lcd.print(":");
      lcd.print(PumpOnTime.second());
      sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
      // Проверка совпадения текущего времени с заранее заданными
      for (int i = 0; i <= timeCount; i++) {
        if (PumpOnTime.year() >= storedYears[i] &&
            PumpOnTime.month() >= storedMonths[i] &&
            PumpOnTime.day() >= storedDays[i] &&
            PumpOnTime.hour() >= storedHours[i] &&
            PumpOnTime.minute() >= storedMinutes[i]) {
          // Сдвиг элементов массива и уменьшение размера
          for (int j = i; j <= timeCount - 1; j++) {
            storedYears[j] = storedYears[j + 1];
            storedMonths[j] = storedMonths[j + 1];
            storedDays[j] = storedDays[j + 1];
            storedHours[j] = storedHours[j + 1];
            storedMinutes[j] = storedMinutes[j + 1];
          }
          timeCount--; // Уменьшение счетчика записей в массиве
        }
      }
    } else if (getLowerSensorState() && PumpOn) {
      digitalWrite(PumpPin, LOW); // Выключение насоса при активации нижнего датчика
      PumpOn = false; // Установка флага выключенного насоса
      sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
    } else if (getLowerSensorState() && getUpperSensorState()) {  // **Добавление запрещенного режима*
      digitalWrite(PumpPin, LOW); // Выключение насоса при активации нижнего датчика
      PumpOn = false; // Установка флага выключенного насоса
      lcd.clear();
      lcd.setCursor(9, 1);
      lcd.print("ERROR");
      sendDataStringError();
      // Бесконечный цикл для остановки выполнения кода и отображения ошибки
      while (true) {
        // delay для предотвращения перегрузки цикла
        delay(100);
        }
    } 
    
    if (keypad.getKey() == '*'){ // Проверка нажатия клавиши '*' для выхода из режима аварии
      lcd.clear();
      EMERGENCY = false; // Установка флага оключение режима 
      sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
      break;
    }
    if (ESP_BT.available()) {
      char receivedChar = ESP_BT.read();
      if (receivedChar == '*') {
        char receivedChar = ' ';
        lcd.clear();
        EMERGENCY = false; // Установка флага оключение режима 
        sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
        break;
      }
    }
  } 
}

// Функция управления насосом
void controlPump() {
  while (!isPumpOnSchedule) { // Бесконечный цикл до выполнения условия
    float waterTemperature = getWaterTemperature(); // Получение температуры воды
    float ambientTemperature = getAmbientTemperature(); // Получение окружающей температуры
    lcd.setCursor(0, 0); // Установка курсора в позицию (0, 0) на LCD
    lcd.print("Water Temp: "); // Вывод текста "Water Temp: "
    lcd.print(getWaterTemperature()); // Вывод измеренной температуры воды на дисплей
    lcd.setCursor(0, 1); // Установка курсора в позицию (0, 1) на LCD
    lcd.print("Ambient Temp:"); // Вывод текста "AmbientTemperature"
    lcd.print(getAmbientTemperature()); // Вывод измеренной температуры воздуха на дисплей
    sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
    // Проверка состояния верхнего датчика и включение насоса
    if (getUpperSensorState() && !PumpOn && !getLowerSensorState()) {
      // Проверка температуры воды и воздуха перед включением насоса
      if (waterTemperature > 0 && ambientTemperature > 0) {
        digitalWrite(PumpPin, HIGH); // Включение насоса
        PumpOn = true; // Установка флага включенного насоса
        PumpOnFirstTime = true; // Установка флага первого включения насоса 
        isPumpOnTemperature = true; // Установка флага срабатывания isPumpOnTemperature
        PumpOnTime = rtc.now(); // Получение текущей даты и времени
        PumpOnYear = PumpOnTime.year();
        PumpOnMonth = PumpOnTime.month(); 
        PumpOnDay = PumpOnTime.day(); 
        PumpOnHour = PumpOnTime.hour(); 
        PumpOnMinute = PumpOnTime.minute();
        PumpOnSecond = PumpOnTime.second(); 
        lcd.setCursor(0, 2); // Отображение даты и времени на LCD
        lcd.print(PumpOnTime.year());
        lcd.print("-");
        lcd.print(PumpOnTime.month());
        lcd.print("-");
        lcd.print(PumpOnTime.day());
        lcd.print(" ");
        lcd.print(PumpOnTime.hour());
        lcd.print(":");
        lcd.print(PumpOnTime.minute());
        lcd.print(":");
        lcd.print(PumpOnTime.second());
        lcd.setCursor(0, 3);
        lcd.print("Mode: Waiting");
        sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
    }
    } else if (waterTemperature <= 0 || ambientTemperature <= 0) {
      isPumpOnTemperature = false; // Сброс флага срабатывания isPumpOnTemperature
      isPumpOnSchedule = true; //  Установка флага срабатывания isPumpOnSchedule
      sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
      }
    else if (getLowerSensorState() && PumpOn) { // Проверка состояния нижнего датчика и выключение насоса при необходимости
      digitalWrite(PumpPin, LOW); // Выключение насоса
      PumpOn = false; // Сброс флага включенного насоса
      isPumpOnSchedule = true; // Установка флага срабатывания isPumpOnSchedule
      sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
    }
    else if (getLowerSensorState() && getUpperSensorState()) {  // **Добавление запрещенного режима*
      digitalWrite(PumpPin, LOW); // Выключение насоса при активации нижнего датчика
      PumpOn = false; // Установка флага выключенного насоса
      lcd.clear();
      lcd.setCursor(9, 1);
      lcd.print("ERROR");
      sendDataStringError();
      // Бесконечный цикл для остановки выполнения кода и отображения ошибки
      while (true) {
        // delay для предотвращения перегрузки цикла
        delay(100);
        }
    } 
  }
}

void setup() {
  // Инициализация последовательной связи
  Serial.begin(115200); 

  // Установка режимов пинов
  pinMode(upperSensorPin, INPUT); // Установка верхнего датчика в режим входа
  pinMode(lowerSensorPin, INPUT); // Установка нижнего датчика в режим входа
  pinMode(PumpPin, OUTPUT); // Установка пина насоса в режим вывода

  sensors.begin(); // Запуск датчика температуры DS18B20
  
  ESP_BT.begin("ESP32_Automatic_Pump");   // Имя устройства Bluetooth

  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  preferences.begin("rtc", false); // Инициализация секции "rtc" в NVS (Non-Volatile Storage)
  bool isTimeSet = preferences.getBool("timeSet", false);

  if (!isTimeSet) {
    Serial.println("Setting time from computer...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    preferences.putBool("timeSet", true);
  }

  preferences.end(); // Закрываем NVS секцию

  // Инициализация LCD дисплея
  lcd.init(); 
  lcd.backlight(); 
  lcd.clear(); 
  lcd.setCursor(0, 1);
  lcd.print("Enter year: ");
}

void loop() {
  char key = keypad.getKey(); // Считывание нажатой клавиши
  digitalWrite(PumpPin, LOW); // Выключение насоса
  
  if (key) { // Проверка наличия нажатой клавиши
    switch (inputState) { // Переключение состояний в зависимости от текущего состояния ввода
      case InputState::Year: // Состояние ввода года
        if (key >= '0' && key <= '9' && yearInput.length() < 4) { // Проверка ввода цифр для года
          yearInput += key; // Добавление нажатой цифры к строке ввода года
          lcd.setCursor(yearInput.length() - 1, 2); // Установка курсора на LCD в позицию текущей длины строки года
          lcd.print(key); // Вывод нажатой цифры на LCD
        } else if (key == 'B' && yearInput.length() > 0) { // Обработка удаления символа
          yearInput.remove(yearInput.length() - 1); // Удаление последнего символа из строки года
          lcd.setCursor(yearInput.length(), 2); // Установка курсора на LCD в позицию текущей длины строки года
          lcd.print(" "); // Очистка символа на LCD
        } else if (key == 'A' && yearInput.length() == 4) { // Обработка нажатия кнопки для перехода к вводу месяца
          year = yearInput.toInt(); // Преобразование строки года в целое число
          lcd.clear(); // Очистка LCD экрана
          lcd.setCursor(0, 1); // Установка курсора на LCD в начало второй строки
          lcd.print("Enter month: "); // Вывод сообщения на LCD для ввода месяца
          yearInput = ""; // Сброс строки ввода года
          inputState = InputState::Month; // Установка состояния ввода на месяц
        }
        break;

      // Состояние ввода месяца
      case InputState::Month:
        if (key >= '0' && key <= '9' && monthInput.length() < 2) {
          monthInput += key;
          lcd.setCursor(monthInput.length() - 1, 2);
          lcd.print(key);
        } else if (key == 'B' && monthInput.length() > 0) {
          monthInput.remove(monthInput.length() - 1);
          lcd.setCursor(monthInput.length(), 2);
          lcd.print(" ");
        } else if (key == 'A' && monthInput.length() == 2) {
          month = constrain(monthInput.toInt(), 1, 12);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("Enter day:");
          monthInput = "";
          inputState = InputState::Day;
        }
        break;

      // Состояние ввода дня
      case InputState::Day:
        if (key >= '0' && key <= '9' && dayInput.length() < 2) {
          dayInput += key;
          lcd.setCursor(dayInput.length() - 1, 2);
          lcd.print(key);
        } else if (key == 'B' && dayInput.length() > 0) {
          dayInput.remove(dayInput.length() - 1);
          lcd.setCursor(dayInput.length(), 2);
          lcd.print(" ");
        } else if (key == 'A' && dayInput.length() == 2) {
          day = constrain(dayInput.toInt(), 1, 31);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("Enter hour:");
          dayInput = "";
          inputState = InputState::Hour;
        }
        break;

      // Состояние ввода часа
      case InputState::Hour:
        if (key >= '0' && key <= '9' && hourInput.length() < 2) {
          hourInput += key;
          lcd.setCursor(hourInput.length() - 1, 2);
          lcd.print(key);
        } else if (key == 'B' && hourInput.length() > 0) {
          hourInput.remove(hourInput.length() - 1);
          lcd.setCursor(hourInput.length(), 2);
          lcd.print(" ");
        } else if (key == 'A' && hourInput.length() == 2) {
          hour = constrain(hourInput.toInt(), 0, 23);
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("Enter minute:");
          hourInput = "";
          inputState = InputState::Minute;
        }
        break;

      // Состояние ввода минут
      case InputState::Minute:
        if (key >= '0' && key <= '9' && minuteInput.length() < 2) {
          minuteInput += key;
          lcd.setCursor(minuteInput.length() - 1, 2);
          lcd.print(key);
        } else if (key == 'B' && minuteInput.length() > 0) {
          minuteInput.remove(minuteInput.length() - 1);
          lcd.setCursor(minuteInput.length(), 2);
          lcd.print(" ");
        } else if (key == 'A' && minuteInput.length() == 2) {
          minute = constrain(minuteInput.toInt(), 0, 59); // Constrain to 0-59
          lcd.clear();
          lcd.setCursor(0, 1);
          lcd.print("Date & Time Set");
          minuteInput = "";
          inputState = InputState::DateTimeSet;
          storedYears[timeCount] = year;
          storedMonths[timeCount] = month;
          storedDays[timeCount] = day;
          storedHours[timeCount] = hour;
          storedMinutes[timeCount] = minute;
        }
        break;
      
      case InputState::DateTimeSet: // Состояние установки даты и времени
        if (key == 'C') { // Проверка нажатия клавиши 'C'
          // Отображение всех сохраненных записей
          displayEntries(); // Вызов функции для отображения записей 
        } else if (key == 'D') { // Проверка нажатия клавиши 'D'
          lcd.clear();// Подтверждение данных и ожидание совпадения
          bool matchFound = false; // Флаг для определения совпадения с расписанием
          while (!matchFound) { // Цикл до тех пор, пока совпадение не будет найдено
            // Отображение состояния датчиков температуры на LCD
            lcd.setCursor(0, 0);
            lcd.print("Water Temp: ");
            lcd.print(getWaterTemperature());
            lcd.setCursor(0, 1);
            lcd.print("Ambient Temp: ");
            lcd.print(getAmbientTemperature());
            if (PumpOnFirstTime) { // Если насос уже включался
              // Отображение даты и времени последнего включения насоса
              lcd.setCursor(0, 2);
              lcd.print(PumpOnYear);
              lcd.print("-");
              lcd.print(PumpOnMonth);
              lcd.print("-");
              lcd.print(PumpOnDay);
              lcd.print(" ");
              lcd.print(PumpOnHour);
              lcd.print(":");
              lcd.print(PumpOnMinute);
              lcd.print(":");
              lcd.print(PumpOnSecond);
              lcd.setCursor(0, 3);
              lcd.print("Mode: Waiting");

            } else {
              // Очистка строк, если насос не включался
              lcd.setCursor(0, 2);
              lcd.print("                   ");
              lcd.setCursor(0, 3);
              lcd.print("Mode: Waiting");
            }
            sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
            // Получение текущей даты и времени
            DateTime now = rtc.now();
            char buttonPressed = keypad.getKey();// Получение нажатой клавиши
            if (ESP_BT.available()) {
              char receivedChar = ESP_BT.read();
              if (receivedChar == '*') {
                char receivedChar = ' ';
                EMERGENCY_MODE();// Запуск аварийного режима
              } else if (receivedChar == 'B'){ // Если нажата клавиша 'B' (очистка памяти)
              char receivedChar = ' ';
              // Обнуление всех элементов массива и счетчика времени
              for (int i = 0; i < MAX_ENTRIES; i++) {
                storedYears[i] = 0;
                storedMonths[i] = 0;
                storedDays[i] = 0;
                storedHours[i] = 0;
                storedMinutes[i] = 0;
              }
              timeCount = 0; // Обнуление счетчика записей
              lcd.clear(); // Очистка экрана LCD
              lcd.setCursor(0, 1); // Установка курсора на вторую строку
              lcd.print("Memory cleared."); // Вывод сообщения об очистке памяти
              delay(2000); // Опциональная задержка для отображения сообщения
              lcd.clear(); // Очистка экрана LCD
              lcd.setCursor(0, 1); // Установка курсора на вторую строку
              lcd.print("Enter year:"); // Приглашение на ввод года
              inputState = InputState::Year; // Установка состояния ввода года
              break; // Выход из switch-case
              } else if (receivedChar == 'A') { // Если нажата клавиша 'A' (сохранение данных)
              char receivedChar = ' ';
              if (timeCount < MAX_ENTRIES) { // Проверка на заполнение массива
                // Сохранение введенных значений в массиве
                // Сброс переменных для следующего ввода
                storedYears[timeCount] = year;
                storedMonths[timeCount] = month;
                storedDays[timeCount] = day;
                storedHours[timeCount] = hour;
                storedMinutes[timeCount] = minute;
                timeCount++; // Увеличение счетчика записей
                // Сброс переменных ввода для следующей записи
                year = 0;
                month = 0;
                day = 0;
                hour = 0;
                minute = 0;
                yearInput = "";
                monthInput = "";
                dayInput = "";
                hourInput = "";
                minuteInput = "";
                lcd.clear(); // Очистка экрана LCD
                lcd.setCursor(0, 1); // Установка курсора на вторую строку
                lcd.print("Enter year:"); // Приглашение на ввод года
                inputState = InputState::Year; // Установка состояния ввода года
                break; // Выход из switch-case
              }
            }
            } if (buttonPressed == 'B') { // Если нажата клавиша 'B' (очистка памяти)
              // Обнуление всех элементов массива и счетчика времени
              for (int i = 0; i < MAX_ENTRIES; i++) {
                storedYears[i] = 0;
                storedMonths[i] = 0;
                storedDays[i] = 0;
                storedHours[i] = 0;
                storedMinutes[i] = 0;
              }
              timeCount = 0; // Обнуление счетчика записей
              lcd.clear(); // Очистка экрана LCD
              lcd.setCursor(0, 1); // Установка курсора на вторую строку
              lcd.print("Memory cleared."); // Вывод сообщения об очистке памяти
              delay(2000); // Опциональная задержка для отображения сообщения
              lcd.clear(); // Очистка экрана LCD
              lcd.setCursor(0, 1); // Установка курсора на вторую строку
              lcd.print("Enter year:"); // Приглашение на ввод года
              inputState = InputState::Year; // Установка состояния ввода года
              break; // Выход из switch-case
            } else if (buttonPressed == 'A') { // Если нажата клавиша 'A' (сохранение данных)
              if (timeCount < MAX_ENTRIES) { // Проверка на заполнение массива
                // Сохранение введенных значений в массиве
                // Сброс переменных для следующего ввода
                storedYears[timeCount] = year;
                storedMonths[timeCount] = month;
                storedDays[timeCount] = day;
                storedHours[timeCount] = hour;
                storedMinutes[timeCount] = minute;
                timeCount++; // Увеличение счетчика записей
                // Сброс переменных ввода для следующей записи
                year = 0;
                month = 0;
                day = 0;
                hour = 0;
                minute = 0;
                yearInput = "";
                monthInput = "";
                dayInput = "";
                hourInput = "";
                minuteInput = "";
                lcd.clear(); // Очистка экрана LCD
                lcd.setCursor(0, 1); // Установка курсора на вторую строку
                lcd.print("Enter year:"); // Приглашение на ввод года
                inputState = InputState::Year; // Установка состояния ввода года
                break; // Выход из switch-case
              }
            } else if (buttonPressed == '*') { // Если нажата клавиша '*' (аварийный режим)
              EMERGENCY_MODE(); // Запуск аварийного режима
            } else if (buttonPressed == 'C') { // Если нажата клавиша 'C' (отображение записей)
              lcd.clear(); // Очистка экрана LCD
              displayEntries(); // Отображение сохраненных записей
              delay(10000); // Задержка перед очисткой экрана
              lcd.clear(); 
            }
            // Проверка совпадения введенной даты с сохраненными записями
            for (int i = 0; i <= timeCount; i++) {
              if (now.year() == storedYears[i] &&
                now.month() == storedMonths[i] &&
                now.day() == storedDays[i] &&
                now.hour() == storedHours[i] &&
                now.minute() == storedMinutes[i]) {
                isPumpOnSchedule = false; // Сброс флага включения насоса по расписанию
                controlPump(); // Вызов функции управления насосом
                if (!isPumpOnTemperature) { // Если насос не включен из-за температуры
                  storedHours[i] = (storedHours[i] + 1) % 24; // Увеличение часов на 1 час
                  sendDataString(); // Вызов функции для формирования и отправки строки данных по Bluetooth
                } else { // Если насос был включен 
                  // Удаление записи из массива и уменьшение счетчика
                  for (int j = i; j < timeCount; j++) {
                    storedYears[j] = storedYears[j + 1];
                    storedMonths[j] = storedMonths[j + 1];
                    storedDays[j] = storedDays[j + 1];
                    storedHours[j] = storedHours[j + 1];
                    storedMinutes[j] = storedMinutes[j + 1];
                  }
                  timeCount--; // Уменьшение счетчика записей
                  }
                break; // Выход из цикла
                }
            }
          }
        } else if (key == 'B') { // Если нажата клавиша 'B' (очистка памяти)
          // Обнуление всех элементов массива и счетчика времени
          for (int i = 0; i < MAX_ENTRIES; i++) {
            storedYears[i] = 0;
            storedMonths[i] = 0;
            storedDays[i] = 0;
            storedHours[i] = 0;
            storedMinutes[i] = 0;
          }
          timeCount = 0; // Обнуление счетчика записей
          lcd.clear(); // Очистка экрана LCD
          lcd.setCursor(0, 1); // Установка курсора на вторую строку
          lcd.print("Memory cleared."); // Вывод сообщения об очистке памяти
          delay(2000); // Опциональная задержка для отображения сообщения
          lcd.clear(); // Очистка экрана LCD
          lcd.setCursor(0, 1); // Установка курсора на вторую строку
          lcd.print("Enter year:"); // Приглашение на ввод года
          inputState = InputState::Year; // Установка состояния ввода года
        } else if (key == 'A') { // Если нажата клавиша 'A' (сохранение данных)
          if (timeCount < MAX_ENTRIES) { // Проверка на заполнение массива
            // Сохранение введенных значений в массиве
            // Сброс переменных для следующего ввода
            storedYears[timeCount] = year;
            storedMonths[timeCount] = month;
            storedDays[timeCount] = day;
            storedHours[timeCount] = hour;
            storedMinutes[timeCount] = minute;
            timeCount++; // Увеличение счетчика записей
            // Сброс переменных ввода для следующей записи
            year = 0;
            month = 0;
            day = 0;
            hour = 0;
            minute = 0;
            yearInput = "";
            monthInput = "";
            dayInput = "";
            hourInput = "";
            minuteInput = "";
            lcd.clear(); // Очистка экрана LCD
            lcd.setCursor(0, 1); // Установка курсора на вторую строку
            lcd.print("Enter year:"); // Приглашение на ввод года
            inputState = InputState::Year; // Установка состояния ввода года
          }
        }
    break;
    }   
  }
}

