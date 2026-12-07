// Estados del sistema
enum Estado { DETENIDO, GRABANDO };
Estado estadoActual = DETENIDO;

// Patrones Morse en ms (REC para grabando, STP para detenido)
const unsigned int patronGrabando[] = {100, 100, 300, 100, 100, 300, 100, 300, 300, 100, 100, 100, 300, 100, 100, 800};
const int lenGrabando = 16;

const unsigned int patronDetenido[] = {100, 100, 100, 100, 100, 300, 300, 300, 100, 100, 300, 100, 300, 100, 100, 800};
const int lenDetenido = 16;

int pasoActual = 0;
unsigned long tiempoAnterior = 0;
bool ledEncendido = false;

static void uart_init_9600() {
  UBRR0 = 103;                               // ~9600 baudios con F_CPU = 16 MHz
  UCSR0B = (1 << TXEN0) | (1 << RXEN0);      // Habilitar transmisor y receptor
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);    // Trama 8N1
}

static inline uint8_t uart_hay_dato() {
  return (UCSR0A & (1 << RXC0)) != 0;        // RXC0 = 1 indica byte recibido listo
}

static inline char uart_leer() {
  return UDR0;                               // Leer buffer de recepción
}

static inline void uart_enviar(char c) {
  while (!(UCSR0A & (1 << UDRE0))) {         // Esperar buffer de transmision vacío
  }
  UDR0 = c;                                  // Escribir byte a transmitir
}

static inline void apagar_ambos() {
  PORTB &= ~((1 << PB5) | (1 << PB4));       // Apaga Pin13 y Pin12
  ledEncendido = false;
}

static inline void led_activo(Estado est, bool encendido) {
  apagar_ambos();
  ledEncendido = encendido;
  if (!encendido) {
    return;
  }
  if (est == DETENIDO) {
    PORTB |= (1 << PB5);                     // Morse para Pin13 (Detenido)
  } else {
    PORTB |= (1 << PB4);                     // Morse para Pin12 (Grabando)
  }
}

void setup() {
  DDRB |= (1 << PB5) | (1 << PB4);           // Configurar Pin13 y Pin12 como salida
  apagar_ambos();
  uart_init_9600();
  tiempoAnterior = millis();
}

void loop() {
  // 1. Atencion inmediata a comandos UART
  if (uart_hay_dato()) {
    char cmd = uart_leer();
    if (cmd == '1') {
      estadoActual = GRABANDO;
      pasoActual = 0;
      tiempoAnterior = millis();
      apagar_ambos();
      uart_enviar('A');
    } else if (cmd == '0') {
      estadoActual = DETENIDO;
      pasoActual = 0;
      tiempoAnterior = millis();
      apagar_ambos();
      uart_enviar('A');
    }
  }

  // 2. Maquina de estados para el parpadeo Morse
  unsigned long ahora = millis();
  const unsigned int* patron = (estadoActual == GRABANDO) ? patronGrabando : patronDetenido;
  int longitud = (estadoActual == GRABANDO) ? lenGrabando : lenDetenido;

  if (ahora - tiempoAnterior >= patron[pasoActual]) {
    tiempoAnterior = ahora;
    bool siguienteEstadoLed = !ledEncendido;
    led_activo(estadoActual, siguienteEstadoLed);

    pasoActual++;
    if (pasoActual >= longitud) {
      pasoActual = 0;
      apagar_ambos();
    }
  }
}
