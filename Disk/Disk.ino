// Пин, на который приходят импульсы (например, от дискового номеронабирателя)
const byte PULSE_PIN = 2;

// Счётчик импульсов.
// volatile — обязательно, т.к. переменная изменяется в прерывании (ISR)
volatile byte pulseCount = 0;

// Время прихода последнего импульса (в миллисекундах)
// volatile — используется и в основном коде, и в ISR
volatile unsigned long lastPulseTime = 0;

// Таймаут между цифрами (если импульсов нет дольше этого времени — цифра завершена)
const unsigned long DIGIT_TIMEOUT = 300;

void setup() 
{
  // Инициализация последовательного порта для вывода цифр
  Serial.begin(9600);

  // Настраиваем пин как вход с подтяжкой к питанию
  // FALLING — импульс фиксируется при переходе с HIGH на LOW
  pinMode(PULSE_PIN, INPUT_PULLUP);

  // Подключаем прерывание к пину
  // При каждом спаде сигнала вызывается функция pulseISR
  attachInterrupt(digitalPinToInterrupt(PULSE_PIN), pulseISR, FALLING);
}

void loop() 
{
  // Текущее время работы Arduino
  unsigned long now = millis();

  // --- Копируем данные, изменяемые в прерывании ---
  // Отключаем прерывания, чтобы избежать "рваных" значений
  noInterrupts();
  byte currentCount = pulseCount;
  unsigned long lastPulse = lastPulseTime;
  interrupts();
  // --- Прерывания снова включены ---

  // Если были импульсы и с момента последнего импульса прошло больше таймаута,
  // считаем, что цифра полностью набрана
  if (currentCount > 0 && (now - lastPulse) > DIGIT_TIMEOUT) 
  {
    // В дисковом наборе:
    // 1–9 → соответствующее количество импульсов
    // 0 → 10 импульсов
    byte digit = (currentCount == 10) ? 0 : currentCount;

    // Выводим полученную цифру в Serial
    Serial.println(digit);

    // Сбрасываем счётчик импульсов для следующей цифры
    noInterrupts();
    pulseCount = 0;
    interrupts();
  }
}

// Обработчик прерывания — вызывается при каждом импульсе
void pulseISR() 
{
  unsigned long now = millis();

  // Переменная хранит время предыдущего вызова ISR
  // static — сохраняет значение между вызовами функции
  static unsigned long lastISRTime = 0;

  // Антидребезг:
  // если импульсы приходят чаще, чем раз в 10 мс — игнорируем
  if (now - lastISRTime < 10) return;

  lastISRTime = now;

  // Увеличиваем счётчик импульсов
  pulseCount++;

  // Запоминаем время последнего валидного импульса
  lastPulseTime = now;
}