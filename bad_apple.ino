
#include <Arduino.h>
#include <DMDESP.h>
#include <pgmspace.h>

#include "bad_apple.h"

// ========================================
// KONFIGURASI LED MATRIX
// ========================================

#define DISPLAYS_WIDE 2
#define DISPLAYS_HIGH 1

#define SCREEN_WIDTH 64
#define SCREEN_HEIGHT 16

// ========================================
// KONFIGURASI ANIMASI
// ========================================

#define FRAME_SIZE 128
#define FPS 8
#define FRAME_INTERVAL (1000 / FPS)

// ========================================
// INISIALISASI DMDESP
// ========================================

DMDESP Disp(DISPLAYS_WIDE, DISPLAYS_HIGH);

// ========================================
// DATA ANIMASI
// ========================================

// badApple[] berasal dari bad_apple.h
const uint32_t TOTAL_FRAMES = sizeof(badApple) / FRAME_SIZE;

static_assert(
  sizeof(badApple) % FRAME_SIZE == 0,
  "Ukuran data Bad Apple tidak valid!"
);

// Buffer untuk satu frame
uint8_t frameBuffer[FRAME_SIZE];

// ========================================
// VARIABEL PLAYBACK
// ========================================

uint32_t currentFrame = 0;
uint32_t lastFrameTime = 0;

// ========================================
// MEMBACA FRAME DARI PROGMEM
// ========================================

void loadFrame(uint32_t frameIndex) {

  uint32_t offset = frameIndex * FRAME_SIZE;

  for (uint16_t i = 0; i < FRAME_SIZE; i++) {

    frameBuffer[i] = pgm_read_byte(
      &badApple[offset + i]
    );

  }
}

// ========================================
// MENAMPILKAN FRAME KE P10
// ========================================

void displayFrame() {

  // Bersihkan layar
  Disp.clear(Bitmap::Black);

  for (uint8_t y = 0; y < SCREEN_HEIGHT; y++) {

    for (uint8_t x = 0; x < SCREEN_WIDTH; x++) {

      // Posisi pixel dalam bitmap
      uint16_t bitIndex = y * SCREEN_WIDTH + x;

      uint8_t byteIndex = bitIndex / 8;

      uint8_t bitPosition = 7 - (bitIndex % 8);

      // Baca status pixel
      bool pixel = (
        frameBuffer[byteIndex] & (1 << bitPosition)
      );

      // Tampilkan pixel
      if (pixel) {

        Disp.setPixel(
          x,
          y,
          Bitmap::White
        );

      }

    }

  }

}

// ========================================
// SETUP
// ========================================

void setup() {

  Serial.begin(115200);

  Serial.println();
  Serial.println("========================");
  Serial.println("   BAD APPLE PLAYER");
  Serial.println("========================");

  // Inisialisasi LED Matrix
  Disp.start();

  Disp.setBrightness(50);

  Disp.clear(Bitmap::Black);

  Serial.print("Resolusi: ");
  Serial.print(SCREEN_WIDTH);
  Serial.print("x");
  Serial.println(SCREEN_HEIGHT);

  Serial.print("FPS: ");
  Serial.println(FPS);

  Serial.print("Total frame: ");
  Serial.println(TOTAL_FRAMES);

  Serial.print("Ukuran data: ");
  Serial.print(sizeof(badApple));
  Serial.println(" byte");

  if (TOTAL_FRAMES == 0) {

    Serial.println("ERROR: Data animasi kosong!");

    while (true) {
      Disp.loop();
      yield();
    }

  }

  Serial.println("Bad Apple siap dimainkan!");

  lastFrameTime = millis();

}

// ========================================
// LOOP
// ========================================

void loop() {

  // Refresh LED Matrix
  Disp.loop();

  // Kontrol kecepatan animasi
  uint32_t currentTime = millis();

  if (currentTime - lastFrameTime >= FRAME_INTERVAL) {

    lastFrameTime = currentTime;

    // Baca frame
    loadFrame(currentFrame);

    // Tampilkan frame
    displayFrame();

    // Lanjut ke frame berikutnya
    currentFrame++;

    // Ulangi animasi dari awal
    if (currentFrame >= TOTAL_FRAMES) {

      currentFrame = 0;

      Serial.println("Animasi diulang!");

    }

  }

  yield();

}
