#pragma once

#include "esphome/core/color.h"
#include "esphome/core/hal.h"
#include "esphome/core/helpers.h"
#include "esphome/components/light/addressable_light.h"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <array>

using esphome::Color;
using esphome::light::AddressableLight;

// ESPHome-порт эффектов GyverLamp/Gunner47 для матрицы 16x16.
// Это практическая адаптация под AddressableLight, без FastLED, EEPROM, UDP и старого приложения.
static constexpr uint8_t GL_WIDTH = 16;
static constexpr uint8_t GL_HEIGHT = 16;
static constexpr uint16_t GL_NUM_LEDS = GL_WIDTH * GL_HEIGHT;
static constexpr uint8_t GL_TEXT_TRANSFORM_NONE = 0;
static constexpr uint8_t GL_TEXT_TRANSFORM_ROT180 = 1;
static constexpr uint8_t GL_TEXT_TRANSFORM_VERTICAL_MIRROR = 2;
static constexpr uint8_t GL_TEXT_TRANSFORM_HORIZONTAL_MIRROR = 3;
static constexpr uint8_t GL_TEXT_TRANSFORM_ROT180_PLUS_VERTICAL_MIRROR = 4;

static constexpr uint8_t GL_EFFECT_COUNT = 87;

static constexpr uint8_t GL_DEFAULT_SPEED = 180;
static constexpr uint8_t GL_DEFAULT_SCALE = 50;
static constexpr uint8_t GL_DEFAULT_BRIGHTNESS = 60;
static constexpr uint8_t GL_MIN_BRIGHTNESS = 30;
static constexpr uint8_t GL_MAX_BRIGHTNESS = 100;

inline int GL_effect_index_clamped(int index) {
  if (index < 0) return GL_EFFECT_COUNT - 1;
  if (index >= GL_EFFECT_COUNT) return 0;
  return index;
}

inline uint8_t GL_sanitize_speed(uint8_t value) {
  if (value < 1) return GL_DEFAULT_SPEED;
  return value;
}

inline uint8_t GL_sanitize_scale(uint8_t value) {
  if (value < 1 || value > 100) return GL_DEFAULT_SCALE;
  return value;
}

inline uint8_t GL_sanitize_brightness(uint8_t value) {
  if (value == 0) return GL_DEFAULT_BRIGHTNESS;
  if (value < GL_MIN_BRIGHTNESS) return GL_MIN_BRIGHTNESS;
  if (value > GL_MAX_BRIGHTNESS) return GL_MAX_BRIGHTNESS;
  return value;
}

inline uint8_t GL_brightness_float_to_percent(float value) {
  int percent = static_cast<int>(std::lround(value * 100.0f));
  if (percent < GL_MIN_BRIGHTNESS) percent = GL_MIN_BRIGHTNESS;
  if (percent > GL_MAX_BRIGHTNESS) percent = GL_MAX_BRIGHTNESS;
  return static_cast<uint8_t>(percent);
}

inline std::array<uint8_t, GL_EFFECT_COUNT> GL_default_speed_profiles() {
  std::array<uint8_t, GL_EFFECT_COUNT> values{};
  values.fill(GL_DEFAULT_SPEED);
  return values;
}

inline std::array<uint8_t, GL_EFFECT_COUNT> GL_default_scale_profiles() {
  std::array<uint8_t, GL_EFFECT_COUNT> values{};
  values.fill(GL_DEFAULT_SCALE);
  return values;
}

inline std::array<uint8_t, GL_EFFECT_COUNT> GL_default_brightness_profiles() {
  std::array<uint8_t, GL_EFFECT_COUNT> values{};
  values.fill(GL_DEFAULT_BRIGHTNESS);
  return values;
}

inline void GL_reset_effect_profiles(std::array<uint8_t, GL_EFFECT_COUNT> &speed,
                                     std::array<uint8_t, GL_EFFECT_COUNT> &scale,
                                     std::array<uint8_t, GL_EFFECT_COUNT> &brightness) {
  speed.fill(GL_DEFAULT_SPEED);
  scale.fill(GL_DEFAULT_SCALE);
  brightness.fill(GL_DEFAULT_BRIGHTNESS);
}


inline const char *GL_effect_name_by_index(int index) {
  static const char *const names[GL_EFFECT_COUNT] = {
    "Gyver: Белый свет",
    "Gyver: Цвет",
    "Gyver: Смена цвета",
    "Gyver: Безумие",
    "Gyver: Облака",
    "Gyver: Лава",
    "Gyver: Плазма",
    "Gyver: Радуга 3D",
    "Gyver: Павлин",
    "Gyver: Зебра",
    "Gyver: Лес",
    "Gyver: Океан",
    "Gyver: Мячики",
    "Gyver: Мячики без границ",
    "Gyver: Попкорн",
    "Gyver: Спирали",
    "Gyver: Призмата",
    "Gyver: Дымовые шашки",
    "Gyver: Пламя",
    "Gyver: Огонь 2021",
    "Gyver: Тихий океан",
    "Gyver: Тени",
    "Gyver: ДНК",
    "Gyver: Стая",
    "Gyver: Стая и хищник",
    "Gyver: Мотыльки",
    "Gyver: Лампа с мотыльками",
    "Gyver: Змейки",
    "Gyver: Nexus",
    "Gyver: Шары",
    "Gyver: Синусоид",
    "Gyver: Метаболз",
    "Gyver: Северное сияние",
    "Gyver: Плазменная лампа",
    "Gyver: Лавовая лампа",
    "Gyver: Жидкая лампа",
    "Gyver: Жидкая лампа auto",
    "Gyver: Капли на стекле",
    "Gyver: Матрица",
    "Gyver: Огонь 2012",
    "Gyver: Огонь 2018",
    "Gyver: Огонь 2020",
    "Gyver: Огонь",
    "Gyver: Вихри пламени",
    "Gyver: Разноцветные вихри",
    "Gyver: Магма",
    "Gyver: Кипение",
    "Gyver: Водопад",
    "Gyver: Водопад 4 в 1",
    "Gyver: Бассейн",
    "Gyver: Пульс",
    "Gyver: Радужный пульс",
    "Gyver: Белый пульс",
    "Gyver: Осциллятор",
    "Gyver: Источник",
    "Gyver: Фея",
    "Gyver: Комета",
    "Gyver: Одноцветная комета",
    "Gyver: Две кометы",
    "Gyver: Три кометы",
    "Gyver: Притяжение",
    "Gyver: Парящий огонь",
    "Gyver: Верховой огонь",
    "Gyver: Радужный змей",
    "Gyver: Конфетти",
    "Gyver: Мерцание",
    "Gyver: Дым",
    "Gyver: Разноцветный дым",
    "Gyver: Пикассо",
    "Gyver: Волны",
    "Gyver: Цветные драже",
    "Gyver: Кодовый замок",
    "Gyver: Кубик Рубика",
    "Gyver: Тучка в банке",
    "Gyver: Гроза в банке",
    "Gyver: Осадки",
    "Gyver: Разноцветный дождь",
    "Gyver: Снегопад",
    "Gyver: Звездопад / Метель",
    "Gyver: Прыгуны",
    "Gyver: Светлячки",
    "Gyver: Светлячки со шлейфом",
    "Gyver: Люменьер",
    "Gyver: Пейнтбол",
    "Gyver: Радуга",
    "Gyver: Часы",
    "Gyver: Бегущая строка",
  };
  if (index < 0) index = 0;
  if (index >= GL_EFFECT_COUNT) index = GL_EFFECT_COUNT - 1;
  return names[index];
}

inline int GL_find_effect_index(const char *name) {
  if (name == nullptr) return -1;
  for (int i = 0; i < GL_EFFECT_COUNT; i++) {
    if (strcmp(name, GL_effect_name_by_index(i)) == 0) return i;
  }
  return -1;
}

struct GLParticle {
  float x;
  float y;
  float vx;
  float vy;
  uint8_t hue;
  uint8_t life;
};

inline uint32_t GL_now() { return esphome::millis(); }

inline uint32_t GL_rand(uint32_t max_value) {
  if (max_value == 0) return 0;
  return esphome::random_uint32() % max_value;
}

inline uint32_t GL_rand(uint32_t min_value, uint32_t max_value) {
  if (max_value <= min_value) return min_value;
  return min_value + GL_rand(max_value - min_value);
}

inline float GL_randf(float min_value, float max_value) {
  return min_value + (float(GL_rand(10000)) / 9999.0f) * (max_value - min_value);
}

inline uint8_t GL_u8(int v) {
  if (v < 0) return 0;
  if (v > 255) return 255;
  return uint8_t(v);
}

inline uint8_t GL_qadd8(uint8_t a, uint8_t b) {
  uint16_t t = uint16_t(a) + uint16_t(b);
  return t > 255 ? 255 : uint8_t(t);
}

inline uint8_t GL_qsub8(uint8_t a, uint8_t b) { return a > b ? uint8_t(a - b) : 0; }

inline uint16_t GL_XY(int x, int y) {
  if (x < 0 || x >= GL_WIDTH || y < 0 || y >= GL_HEIGHT) return 0;
  if ((y & 1) == 0) return y * GL_WIDTH + x;
  return y * GL_WIDTH + (GL_WIDTH - 1 - x);
}

inline void GL_draw(AddressableLight &it, int x, int y, Color c) {
  if (x < 0 || x >= GL_WIDTH || y < 0 || y >= GL_HEIGHT) return;
  it[GL_XY(x, y)] = c;
}

inline void GL_draw_text_transform(AddressableLight &it, int x, int y, Color c, uint8_t transform) {
  // Трансформация применяется только к читаемому слою: часы и бегущая строка.
  // 0 = без поворота
  // 1 = поворот 180°
  // 2 = отражение по вертикали/top-bottom
  // 3 = отражение по горизонтали/left-right
  // 4 = поворот 180° + отражение по вертикали/top-bottom
  switch (transform) {
    case GL_TEXT_TRANSFORM_ROT180:
      GL_draw(it, GL_WIDTH - 1 - x, GL_HEIGHT - 1 - y, c);
      break;
    case GL_TEXT_TRANSFORM_VERTICAL_MIRROR:
      GL_draw(it, x, GL_HEIGHT - 1 - y, c);
      break;
    case GL_TEXT_TRANSFORM_HORIZONTAL_MIRROR:
      GL_draw(it, GL_WIDTH - 1 - x, y, c);
      break;
    case GL_TEXT_TRANSFORM_ROT180_PLUS_VERTICAL_MIRROR:
      // Последовательно: 180° -> вертикальное отражение.
      // Для координат 16x16 это эквивалентно X-зеркалу.
      GL_draw(it, GL_WIDTH - 1 - x, y, c);
      break;
    default:
      GL_draw(it, x, y, c);
      break;
  }
}

inline void GL_draw_rot180(AddressableLight &it, int x, int y, Color c) {
  GL_draw_text_transform(it, x, y, c, GL_TEXT_TRANSFORM_ROT180);
}

inline uint8_t GL_text_transform_mode(const char *name) {
  if (name == nullptr) return GL_TEXT_TRANSFORM_ROT180;
  if (strstr(name, "Без") != nullptr || strstr(name, "Normal") != nullptr) return GL_TEXT_TRANSFORM_NONE;
  if (strstr(name, "180") != nullptr) return GL_TEXT_TRANSFORM_ROT180;
  if (strstr(name, "вертик") != nullptr || strstr(name, "Vertical") != nullptr) return GL_TEXT_TRANSFORM_VERTICAL_MIRROR;
  if (strstr(name, "гориз") != nullptr || strstr(name, "Horizontal") != nullptr) return GL_TEXT_TRANSFORM_HORIZONTAL_MIRROR;
  return GL_TEXT_TRANSFORM_ROT180;
}

inline Color GL_get(AddressableLight &it, int x, int y) {
  if (x < 0 || x >= GL_WIDTH || y < 0 || y >= GL_HEIGHT) return Color::BLACK;
  return it[GL_XY(x, y)].get();
}

inline Color GL_scale_color(Color c, uint8_t scale) {
  return Color((uint8_t)((uint16_t)c.r * scale / 255),
               (uint8_t)((uint16_t)c.g * scale / 255),
               (uint8_t)((uint16_t)c.b * scale / 255));
}

inline Color GL_add_color(Color a, Color b) {
  return Color(GL_qadd8(a.r, b.r), GL_qadd8(a.g, b.g), GL_qadd8(a.b, b.b));
}

inline void GL_add(AddressableLight &it, int x, int y, Color c) {
  if (x < 0 || x >= GL_WIDTH || y < 0 || y >= GL_HEIGHT) return;
  it[GL_XY(x, y)] = GL_add_color(it[GL_XY(x, y)].get(), c);
}

inline void GL_fill(AddressableLight &it, Color c) {
  for (uint16_t i = 0; i < it.size(); i++) it[i] = c;
}

inline void GL_fade(AddressableLight &it, uint8_t amount) {
  for (uint16_t i = 0; i < it.size(); i++) it[i] = GL_scale_color(it[i].get(), amount);
}

inline Color GL_hsv(uint8_t h, uint8_t s, uint8_t v) {
  if (s == 0) return Color(v, v, v);
  uint8_t region = h / 43;
  uint8_t remainder = (h - (region * 43)) * 6;
  uint8_t p = (uint16_t(v) * (255 - s)) >> 8;
  uint8_t q = (uint16_t(v) * (255 - ((uint16_t(s) * remainder) >> 8))) >> 8;
  uint8_t t = (uint16_t(v) * (255 - ((uint16_t(s) * (255 - remainder)) >> 8))) >> 8;
  switch (region) {
    case 0: return Color(v, t, p);
    case 1: return Color(q, v, p);
    case 2: return Color(p, v, t);
    case 3: return Color(p, q, v);
    case 4: return Color(t, p, v);
    default: return Color(v, p, q);
  }
}

inline Color GL_blend(Color a, Color b, uint8_t amount_b) {
  uint8_t amount_a = 255 - amount_b;
  return Color((uint8_t)((uint16_t)a.r * amount_a / 255 + (uint16_t)b.r * amount_b / 255),
               (uint8_t)((uint16_t)a.g * amount_a / 255 + (uint16_t)b.g * amount_b / 255),
               (uint8_t)((uint16_t)a.b * amount_a / 255 + (uint16_t)b.b * amount_b / 255));
}

inline Color GL_heat_color(uint8_t temperature) {
  uint8_t t192 = (uint16_t)temperature * 191 / 255;
  uint8_t heatramp = (t192 & 0x3F) << 2;
  if (t192 > 0x80) return Color(255, 255, heatramp);
  if (t192 > 0x40) return Color(255, heatramp, 0);
  return Color(heatramp, 0, 0);
}

inline Color GL_palette(uint8_t palette, uint8_t index, uint8_t brightness = 255) {
  Color c;
  switch (palette) {
    case 0: c = GL_hsv(index, 255, 255); break;                                  // rainbow
    case 1: c = GL_blend(Color(20, 45, 100), Color(240, 245, 255), index); break; // clouds
    case 2: c = GL_heat_color(index); break;                                      // lava/fire
    case 3: c = GL_hsv(index + 160, 255, 255); break;                             // party/plasma
    case 4: c = (index & 0x30) ? Color(255, 255, 255) : Color::BLACK; break;      // zebra
    case 5: c = GL_blend(Color(0, 30, 0), Color(130, 255, 60), index); break;      // forest
    case 6: c = GL_blend(Color(0, 10, 80), Color(0, 240, 255), index); break;      // ocean
    case 7: c = GL_blend(Color(0, 30, 80), Color(160, 255, 230), index); break;    // pacific
    case 8: c = GL_blend(Color(55, 0, 80), GL_heat_color(index), index); break;    // magma
    case 9: c = GL_hsv(85 + (index / 4), 210, 255); break;                        // aurora
    case 10: c = GL_hsv(95 + (index / 2), 240, 255); break;                       // peacock
    case 11: c = Color(index, index, index); break;                               // smoke
    case 12: c = GL_blend(Color(0, 60, 110), Color(170, 240, 255), index); break;  // water
    default: c = GL_hsv(index, 255, 255); break;
  }
  return GL_scale_color(c, brightness);
}

inline float GL_wave_value(float x, float y, float t, float scale, uint8_t variant) {
  float v = sinf(x * scale + t);
  v += sinf(y * scale * (1.21f + 0.03f * variant) + t * 1.31f);
  v += sinf((x + y) * scale * 0.73f + t * 0.77f);
  v += cosf((x - y) * scale * 0.57f - t * 0.91f);
  return v;
}

inline void GL_noise_palette(AddressableLight &it, uint8_t speed, uint8_t scale, uint8_t palette, uint8_t variant = 0) {
  float t = GL_now() * (0.00018f + speed * 0.000010f) * (0.6f + variant * 0.08f);
  float sc = 0.09f + scale * 0.0065f;
  for (uint8_t y = 0; y < GL_HEIGHT; y++) {
    for (uint8_t x = 0; x < GL_WIDTH; x++) {
      float v = GL_wave_value(float(x), float(y), t, sc, variant);
      uint8_t idx = GL_u8(128 + int(v * 38.0f));
      if (palette == 0 || palette == 3 || palette == 10) idx += uint8_t(GL_now() / (18 + (260 - speed)));
      GL_draw(it, x, y, GL_palette(palette, idx, 255));
    }
  }
}

inline void GL_line(AddressableLight &it, int x0, int y0, int x1, int y1, Color c) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int err = dx + dy;
  while (true) {
    GL_add(it, x0, y0, c);
    if (x0 == x1 && y0 == y1) break;
    int e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

inline void GL_white(AddressableLight &it) { GL_fill(it, Color(255, 244, 220)); }

inline void GL_solid_color(AddressableLight &it, uint8_t scale) {
  GL_fill(it, GL_hsv((uint16_t)scale * 255 / 100, 255, 255));
}

inline void GL_color_change(AddressableLight &it, uint8_t speed) {
  GL_fill(it, GL_hsv((GL_now() / (260 - speed)) & 0xFF, 255, 255));
}

inline void GL_madness(AddressableLight &it, uint8_t speed) {
  GL_fade(it, 175);
  uint8_t count = 2 + speed / 32;
  for (uint8_t i = 0; i < count; i++) GL_draw(it, GL_rand(GL_WIDTH), GL_rand(GL_HEIGHT), GL_hsv(GL_rand(255), 255, 255));
}

inline void GL_rainbow_3d(AddressableLight &it, uint8_t speed, uint8_t scale) {
  uint8_t t = (GL_now() / (260 - speed)) & 0xFF;
  uint8_t sc = 4 + scale / 4;
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, y, GL_hsv(t + x * sc + y * sc, 255, 255));
}

inline void GL_plasma(AddressableLight &it, uint8_t speed, uint8_t scale) { GL_noise_palette(it, speed, scale, 3, 2); }
inline void GL_ocean(AddressableLight &it, uint8_t speed, uint8_t scale) { GL_noise_palette(it, speed, scale, 6, 1); }

inline void GL_matrix(AddressableLight &it, uint8_t speed, bool initial_run) {
  static int8_t drops[GL_WIDTH];
  if (initial_run) {
    for (uint8_t x = 0; x < GL_WIDTH; x++) drops[x] = -int8_t(GL_rand(GL_HEIGHT));
    GL_fill(it, Color::BLACK);
  }
  GL_fade(it, 135);
  uint8_t chance = 4 + speed / 32;
  for (uint8_t x = 0; x < GL_WIDTH; x++) {
    if (drops[x] < 0) {
      if (GL_rand(100) < chance) drops[x] = 0;
      continue;
    }
    int y = GL_HEIGHT - 1 - drops[x];
    GL_draw(it, x, y, Color(190, 255, 190));
    GL_draw(it, x, y + 1, Color(0, 190, 40));
    GL_draw(it, x, y + 2, Color(0, 80, 20));
    drops[x]++;
    if (drops[x] > GL_HEIGHT + int(GL_rand(3))) drops[x] = -int8_t(GL_rand(8));
  }
}

inline void GL_fire(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run) {
  static uint8_t heat[GL_WIDTH][GL_HEIGHT];
  if (initial_run) {
    memset(heat, 0, sizeof(heat));
    GL_fill(it, Color::BLACK);
  }
  uint8_t cooling = 20 + (100 - scale) / 2;
  uint8_t sparking = 50 + speed / 2;
  for (uint8_t x = 0; x < GL_WIDTH; x++) {
    for (uint8_t y = 0; y < GL_HEIGHT; y++) heat[x][y] = GL_qsub8(heat[x][y], GL_rand(0, ((cooling * 10) / GL_HEIGHT) + 2));
    for (int y = GL_HEIGHT - 1; y >= 2; y--) heat[x][y] = (heat[x][y - 1] + heat[x][y - 2] + heat[x][y - 2]) / 3;
    if (GL_rand(255) < sparking) {
      uint8_t spark_y = GL_rand(2);
      heat[x][spark_y] = GL_qadd8(heat[x][spark_y], GL_rand(150, 255));
    }
    for (uint8_t y = 0; y < GL_HEIGHT; y++) GL_draw(it, x, y, GL_heat_color(heat[x][y]));
  }
}

inline void GL_fire_variant(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run, uint8_t variant) {
  GL_fire(it, GL_u8(speed + variant * 12), GL_u8(scale + variant * 7), initial_run);
  if (variant == 1) {
    for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, y, GL_blend(GL_get(it, x, y), Color(0, 40, 255), y * 6));
  } else if (variant == 2) {
    for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, y, GL_blend(GL_get(it, x, y), GL_hsv(170 + y * 3, 255, 255), y * 4));
  }
}

inline void GL_confetti(AddressableLight &it, uint8_t speed) {
  GL_fade(it, 205);
  for (uint8_t i = 0; i < 1 + speed / 70; i++) GL_draw(it, GL_rand(GL_WIDTH), GL_rand(GL_HEIGHT), GL_hsv(GL_rand(255), 200, 255));
}

inline void GL_rain(AddressableLight &it, uint8_t speed, uint8_t scale) {
  (void)speed;
  for (uint8_t y = 0; y < GL_HEIGHT - 1; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, y, GL_scale_color(GL_get(it, x, y + 1), 220));
  for (uint8_t x = 0; x < GL_WIDTH; x++) {
    if (GL_rand(100) < (2 + scale / 8)) GL_draw(it, x, GL_HEIGHT - 1, GL_hsv(145 + GL_rand(20), 180, 255));
    else GL_draw(it, x, GL_HEIGHT - 1, Color::BLACK);
  }
}

inline void GL_snow(AddressableLight &it, uint8_t speed, uint8_t scale) {
  (void)speed;
  for (uint8_t y = 0; y < GL_HEIGHT - 1; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, y, GL_scale_color(GL_get(it, x, y + 1), GL_rand(100) < 10 ? 210 : 245));
  for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, GL_HEIGHT - 1, GL_rand(100) < (1 + scale / 18) ? Color(210, 230, 255) : Color::BLACK);
}

inline void GL_starfall(AddressableLight &it, uint8_t speed, uint8_t scale) {
  (void)speed;
  GL_fade(it, 205);
  for (int y = 0; y < GL_HEIGHT - 1; y++) for (int x = 0; x < GL_WIDTH; x++) {
    Color c = GL_get(it, x + 1, y + 1);
    if (c.r || c.g || c.b) GL_draw(it, x, y, c);
  }
  if (GL_rand(100) < (2 + scale / 10)) GL_draw(it, GL_rand(GL_WIDTH), GL_HEIGHT - 1, GL_hsv(GL_rand(255), 40, 255));
}

inline void GL_balls(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run, uint8_t count, bool traces, bool paint) {
  static GLParticle p[16];
  if (initial_run) {
    for (uint8_t i = 0; i < 16; i++) {
      p[i].x = GL_randf(0, GL_WIDTH - 1); p[i].y = GL_randf(0, GL_HEIGHT - 1);
      p[i].vx = GL_randf(-0.35f, 0.35f); p[i].vy = GL_randf(-0.35f, 0.35f);
      p[i].hue = GL_rand(255); p[i].life = 255;
    }
    GL_fill(it, Color::BLACK);
  }
  GL_fade(it, traces ? 210 : 0);
  float sp = 0.08f + speed * 0.0017f;
  count = count > 16 ? 16 : count;
  for (uint8_t i = 0; i < count; i++) {
    p[i].x += p[i].vx * sp * 3.0f; p[i].y += p[i].vy * sp * 3.0f;
    if (p[i].x < 0) { p[i].x = 0; p[i].vx = fabsf(p[i].vx); }
    if (p[i].x > GL_WIDTH - 1) { p[i].x = GL_WIDTH - 1; p[i].vx = -fabsf(p[i].vx); }
    if (p[i].y < 0) { p[i].y = 0; p[i].vy = fabsf(p[i].vy); }
    if (p[i].y > GL_HEIGHT - 1) { p[i].y = GL_HEIGHT - 1; p[i].vy = -fabsf(p[i].vy); }
    Color c = paint ? GL_hsv((uint8_t)(p[i].hue + GL_now() / 18), 220, 255) : GL_hsv(p[i].hue, 220, 255);
    GL_add(it, int(p[i].x), int(p[i].y), c);
    if (scale > 50) { GL_add(it, int(p[i].x) + 1, int(p[i].y), GL_scale_color(c, 90)); GL_add(it, int(p[i].x), int(p[i].y) + 1, GL_scale_color(c, 90)); }
  }
}

inline void GL_popcorn(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run) {
  static GLParticle p[18];
  if (initial_run) { memset(p, 0, sizeof(p)); GL_fill(it, Color::BLACK); }
  GL_fade(it, 210);
  for (uint8_t i = 0; i < 18; i++) {
    if (p[i].life == 0 && GL_rand(100) < (2 + scale / 10)) {
      p[i].x = GL_rand(GL_WIDTH); p[i].y = 0; p[i].vx = GL_randf(-0.12f, 0.12f); p[i].vy = GL_randf(0.55f, 1.35f); p[i].hue = GL_rand(255); p[i].life = 255;
    }
    if (p[i].life) {
      p[i].x += p[i].vx * (0.4f + speed * 0.004f); p[i].y += p[i].vy * (0.18f + speed * 0.002f); p[i].vy -= 0.045f;
      if (p[i].y < 0 || p[i].y >= GL_HEIGHT || p[i].x < 0 || p[i].x >= GL_WIDTH) p[i].life = 0;
      else { GL_add(it, int(p[i].x), int(p[i].y), GL_hsv(p[i].hue, 190, p[i].life)); p[i].life = GL_qsub8(p[i].life, 8); }
    }
  }
}

inline void GL_spiro(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 225);
  float t = GL_now() * (0.001f + speed * 0.00002f);
  float r1 = 3.0f + scale * 0.04f;
  float r2 = 5.5f - scale * 0.02f;
  for (uint8_t i = 0; i < 5; i++) {
    float a = t * (1.0f + i * 0.13f) + i * 1.256f;
    int x = int(7.5f + cosf(a) * r1 + cosf(a * 2.7f) * r2 * 0.35f);
    int y = int(7.5f + sinf(a * 1.3f) * r1 + sinf(a * 2.1f) * r2 * 0.35f);
    GL_add(it, x, y, GL_hsv(uint8_t(i * 48 + GL_now() / 30), 255, 255));
  }
}

inline void GL_prismata(AddressableLight &it, uint8_t speed, uint8_t scale) {
  float t = GL_now() * (0.0005f + speed * 0.000012f);
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) {
    float cx = x - 7.5f, cy = y - 7.5f;
    float d = sqrtf(cx * cx + cy * cy);
    float a = atan2f(cy, cx);
    uint8_t h = uint8_t(128 + 127 * sinf(d * (0.45f + scale * 0.01f) - t * 5.0f + floorf(a * 4.0f) * 0.7f));
    GL_draw(it, x, y, GL_hsv(h, 240, 255));
  }
}

inline void GL_smokeballs(AddressableLight &it, uint8_t speed, uint8_t scale, bool colored, bool initial_run) {
  GL_fade(it, 218);
  if (initial_run) GL_fill(it, Color::BLACK);
  for (uint8_t i = 0; i < 3 + scale / 18; i++) {
    int x = GL_rand(GL_WIDTH), y = GL_rand(GL_HEIGHT);
    uint8_t v = GL_rand(70, 180);
    Color c = colored ? GL_hsv(GL_rand(255), 80, v) : Color(v, v, v);
    GL_add(it, x, y, c);
    GL_add(it, x + 1, y, GL_scale_color(c, 100));
    GL_add(it, x - 1, y, GL_scale_color(c, 100));
    GL_add(it, x, y + 1, GL_scale_color(c, 100));
    GL_add(it, x, y - 1, GL_scale_color(c, 100));
  }
  (void)speed;
}

inline void GL_flame(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run) {
  GL_fire(it, GL_u8(speed + 25), GL_u8(scale + 20), initial_run);
  uint8_t t = GL_now() / 25;
  for (uint8_t y = 0; y < GL_HEIGHT; y++) {
    int x = 7 + int(5.0f * sinf(y * 0.47f + t * 0.05f));
    GL_line(it, 7, 0, x, y, GL_hsv(18 + y * 3, 220, 120));
  }
}

inline void GL_shadows(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_noise_palette(it, speed, scale, 0, 5);
  float t = GL_now() * (0.0008f + speed * 0.00001f);
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) {
    uint8_t shade = GL_u8(150 + 105 * sinf(x * 0.55f + y * 0.21f + t * 4.0f));
    GL_draw(it, x, y, GL_scale_color(GL_get(it, x, y), shade));
  }
}

inline void GL_dna(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 180);
  float t = GL_now() * (0.001f + speed * 0.000015f);
  float amp = 3.0f + scale * 0.035f;
  for (uint8_t y = 0; y < GL_HEIGHT; y++) {
    int x1 = int(7.5f + sinf(y * 0.65f + t * 4.0f) * amp);
    int x2 = int(7.5f + sinf(y * 0.65f + t * 4.0f + 3.14159f) * amp);
    GL_draw(it, x1, y, GL_hsv(y * 12 + GL_now() / 30, 255, 255));
    GL_draw(it, x2, y, GL_hsv(128 + y * 12 + GL_now() / 30, 255, 255));
    if ((y & 3) == 0) GL_line(it, x1, y, x2, y, Color(60, 60, 120));
  }
}

inline void GL_butterflies(AddressableLight &it, uint8_t speed, uint8_t scale, bool lamp, bool initial_run) {
  static GLParticle p[14];
  uint8_t count = lamp ? 6 : 12;
  if (initial_run) {
    for (uint8_t i = 0; i < 14; i++) { p[i].x = GL_randf(0, 15); p[i].y = GL_randf(0, 15); p[i].vx = GL_randf(-0.45f, 0.45f); p[i].vy = GL_randf(-0.35f, 0.35f); p[i].hue = GL_rand(255); p[i].life = 255; }
    GL_fill(it, lamp ? Color(30, 16, 5) : Color::BLACK);
  }
  GL_fade(it, lamp ? 235 : 205);
  float sp = 0.05f + speed * 0.0015f;
  for (uint8_t i = 0; i < count; i++) {
    p[i].vx += GL_randf(-0.04f, 0.04f); p[i].vy += GL_randf(-0.04f, 0.04f);
    if (p[i].vx > 0.7f) p[i].vx = 0.7f; if (p[i].vx < -0.7f) p[i].vx = -0.7f;
    if (p[i].vy > 0.6f) p[i].vy = 0.6f; if (p[i].vy < -0.6f) p[i].vy = -0.6f;
    p[i].x += p[i].vx * sp * 4.0f; p[i].y += p[i].vy * sp * 4.0f;
    if (p[i].x < 0 || p[i].x > 15) p[i].vx = -p[i].vx;
    if (p[i].y < 0 || p[i].y > 15) p[i].vy = -p[i].vy;
    p[i].x = fminf(15, fmaxf(0, p[i].x)); p[i].y = fminf(15, fmaxf(0, p[i].y));
    Color c = GL_hsv(p[i].hue + uint8_t(GL_now() / 50), 190, 255);
    GL_add(it, int(p[i].x), int(p[i].y), c);
    if (scale > 45) { GL_add(it, int(p[i].x) + 1, int(p[i].y), GL_scale_color(c, 70)); GL_add(it, int(p[i].x) - 1, int(p[i].y), GL_scale_color(c, 70)); }
  }
}

inline void GL_snakes(AddressableLight &it, uint8_t speed, uint8_t scale, bool rainbow, bool initial_run) {
  static GLParticle p[5];
  uint8_t count = rainbow ? 1 : 3 + scale / 40;
  if (initial_run) {
    for (uint8_t i = 0; i < 5; i++) { p[i].x = GL_rand(GL_WIDTH); p[i].y = GL_rand(GL_HEIGHT); p[i].vx = 1; p[i].vy = 0; p[i].hue = GL_rand(255); }
    GL_fill(it, Color::BLACK);
  }
  GL_fade(it, 210);
  for (uint8_t i = 0; i < count; i++) {
    if (GL_rand(100) < 28) {
      uint8_t d = GL_rand(4);
      p[i].vx = d == 0 ? 1 : d == 1 ? -1 : 0;
      p[i].vy = d == 2 ? 1 : d == 3 ? -1 : 0;
    }
    p[i].x += p[i].vx * (0.3f + speed * 0.004f);
    p[i].y += p[i].vy * (0.3f + speed * 0.004f);
    if (p[i].x < 0) p[i].x = 15; if (p[i].x > 15) p[i].x = 0; if (p[i].y < 0) p[i].y = 15; if (p[i].y > 15) p[i].y = 0;
    GL_draw(it, int(p[i].x), int(p[i].y), GL_hsv(rainbow ? uint8_t(GL_now() / 12) : p[i].hue, 255, 255));
  }
}

inline void GL_nexus(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 180);
  float t = GL_now() * (0.0008f + speed * 0.000012f);
  for (uint8_t i = 0; i < 6; i++) {
    int x = int(7.5f + cosf(t * (1.0f + i * 0.15f) + i) * (3.0f + scale * 0.04f));
    int y = int(7.5f + sinf(t * (1.2f + i * 0.11f) + i * 2) * (3.0f + scale * 0.04f));
    GL_line(it, 7, 7, x, y, GL_hsv(i * 42 + GL_now() / 25, 255, 120));
    GL_add(it, x, y, GL_hsv(i * 42 + GL_now() / 25, 255, 255));
  }
}

inline void GL_spheres(AddressableLight &it, uint8_t speed, uint8_t scale, uint8_t palette) {
  float t = GL_now() * (0.0005f + speed * 0.000012f);
  GL_fill(it, Color::BLACK);
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) {
    float v = 0;
    for (uint8_t i = 0; i < 3; i++) {
      float cx = 7.5f + sinf(t * (2.0f + i * 0.7f) + i) * (3.5f + scale * 0.02f);
      float cy = 7.5f + cosf(t * (1.7f + i * 0.5f) + i * 1.7f) * (3.5f + scale * 0.02f);
      float dx = x - cx, dy = y - cy;
      v += 45.0f / (0.7f + dx * dx + dy * dy);
    }
    GL_draw(it, x, y, GL_palette(palette, GL_u8(v * 35), GL_u8(v * 4)));
  }
}

inline void GL_pulse(AddressableLight &it, uint8_t speed, uint8_t scale, uint8_t mode) {
  float t = GL_now() * (0.002f + speed * 0.00002f);
  float radius = (sinf(t) * 0.5f + 0.5f) * (9.0f + scale * 0.04f);
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) {
    float dx = x - 7.5f, dy = y - 7.5f;
    float d = sqrtf(dx * dx + dy * dy);
    uint8_t v = GL_u8(255 - int(fabsf(d - radius) * 70));
    Color c = mode == 0 ? GL_hsv(uint8_t(scale * 2.55f), 220, v) : mode == 1 ? GL_hsv(uint8_t(d * 18 + GL_now() / 20), 255, v) : Color(v, v, v);
    GL_draw(it, x, y, c);
  }
}

inline void GL_comets(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run, uint8_t count, uint8_t mode) {
  static float pos[4];
  static uint8_t hue[4];
  if (initial_run) { for (uint8_t i = 0; i < 4; i++) { pos[i] = GL_randf(0, GL_WIDTH + GL_HEIGHT); hue[i] = GL_rand(255); } GL_fill(it, Color::BLACK); }
  GL_fade(it, mode == 4 ? 225 : 205);
  float len = GL_WIDTH + GL_HEIGHT;
  for (uint8_t i = 0; i < count; i++) {
    pos[i] += 0.06f + speed * 0.003f;
    if (pos[i] > len) { pos[i] -= len; hue[i] = GL_rand(255); }
    int x = int(pos[i]); int y = int(pos[i]) - GL_WIDTH;
    if (y < 0) { y = GL_HEIGHT - 1 - (x / 2); x = x % GL_WIDTH; }
    else { x = GL_WIDTH - 1 - (y / 2); y = y % GL_HEIGHT; }
    Color c = mode == 0 ? GL_hsv(uint8_t(GL_now() / 20 + i * 70), 255, 255) : mode == 1 ? GL_hsv(uint8_t(scale * 2.55f), 255, 255) : mode == 4 ? Color(255, 120, 30) : GL_hsv(hue[i], 220, 255);
    GL_add(it, x, y, c);
    GL_add(it, x - 1, y + 1, GL_scale_color(c, 120));
    GL_add(it, x - 2, y + 2, GL_scale_color(c, 50));
  }
}

inline void GL_attract(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 180);
  float t = GL_now() * (0.0008f + speed * 0.000016f);
  for (uint8_t i = 0; i < 8; i++) {
    float a = t * (1.0f + i * 0.11f) + i * 0.785f;
    int x = int(7.5f + cosf(a) * (1.0f + scale * 0.06f));
    int y = int(7.5f + sinf(a * 1.3f) * (1.0f + scale * 0.06f));
    GL_line(it, x, y, 7, 7, GL_hsv(i * 32 + GL_now() / 40, 255, 90));
    GL_add(it, x, y, GL_hsv(i * 32 + GL_now() / 40, 255, 255));
  }
}

inline void GL_twinkles(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 235);
  for (uint8_t i = 0; i < 1 + scale / 12; i++) if (GL_rand(255) < speed / 2) {
    uint8_t v = GL_rand(90, 255);
    GL_add(it, GL_rand(GL_WIDTH), GL_rand(GL_HEIGHT), GL_hsv(GL_rand(255), 60, v));
  }
}

inline void GL_waves(AddressableLight &it, uint8_t speed, uint8_t scale) {
  float t = GL_now() * (0.0007f + speed * 0.000012f);
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) {
    uint8_t v = GL_u8(128 + 80 * sinf(x * (0.15f + scale * 0.01f) + y * 0.55f + t * 4.0f));
    GL_draw(it, x, y, GL_hsv(130 + v / 8, 220, v));
  }
}

inline void GL_sand(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run) {
  (void)speed;
  if (initial_run) {
    GL_fill(it, Color::BLACK);
    for (uint16_t i = 0; i < 80 + scale; i++) GL_draw(it, GL_rand(GL_WIDTH), GL_rand(GL_HEIGHT), GL_hsv(GL_rand(255), 220, 255));
  }
  for (int y = 0; y < GL_HEIGHT - 1; y++) for (int x = 0; x < GL_WIDTH; x++) {
    Color c = GL_get(it, x, y + 1);
    if ((c.r || c.g || c.b) && GL_rand(100) < 22) { GL_draw(it, x, y, c); GL_draw(it, x, y + 1, Color::BLACK); }
  }
  if (GL_rand(100) < 35) GL_draw(it, GL_rand(GL_WIDTH), GL_HEIGHT - 1, GL_hsv(GL_rand(255), 230, 255));
}

inline void GL_rings(AddressableLight &it, uint8_t speed, uint8_t scale) {
  float t = GL_now() * (0.001f + speed * 0.000015f);
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) {
    float d = sqrtf((x - 7.5f) * (x - 7.5f) + (y - 7.5f) * (y - 7.5f));
    uint8_t v = GL_u8(180 + 75 * sinf(d * (0.8f + scale * 0.01f) - t * 5.0f));
    GL_draw(it, x, y, GL_hsv(uint8_t(d * 22 + GL_now() / 40), 255, v));
  }
}

inline void GL_cube2d(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 165);
  float t = GL_now() * (0.0008f + speed * 0.000016f);
  for (uint8_t i = 0; i < 4; i++) {
    int s = 2 + ((i * 3 + int(t * 4 + scale / 10)) % 12);
    int x0 = (16 - s) / 2;
    int y0 = (16 - s) / 2;
    Color c = GL_hsv(i * 55 + GL_now() / 30, 255, 160);
    GL_line(it, x0, y0, x0 + s, y0, c); GL_line(it, x0 + s, y0, x0 + s, y0 + s, c); GL_line(it, x0 + s, y0 + s, x0, y0 + s, c); GL_line(it, x0, y0 + s, x0, y0, c);
  }
}

inline void GL_picasso(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 220);
  float t = GL_now() * (0.001f + speed * 0.000018f);
  for (uint8_t i = 0; i < 5 + scale / 25; i++) {
    int x1 = int(7.5f + cosf(t * (1 + i * 0.2f) + i) * 7.0f);
    int y1 = int(7.5f + sinf(t * (1 + i * 0.15f) + i * 2) * 7.0f);
    int x2 = int(7.5f + sinf(t * (1 + i * 0.17f) + i * 3) * 7.0f);
    int y2 = int(7.5f + cosf(t * (1 + i * 0.11f) + i) * 7.0f);
    GL_line(it, x1, y1, x2, y2, GL_hsv(i * 40 + GL_now() / 50, 220, 95));
  }
}

inline void GL_rain_variant(AddressableLight &it, uint8_t speed, uint8_t scale, uint8_t variant, bool initial_run) {
  if (initial_run) GL_fill(it, Color::BLACK);
  if (variant == 0) { GL_rain(it, speed, scale); return; }
  if (variant == 1) {
    GL_noise_palette(it, speed, scale, 1, 3);
    for (uint8_t x = 0; x < GL_WIDTH; x++) if (GL_rand(100) < 25) GL_line(it, x, GL_HEIGHT - 1, x + int(GL_rand(3)) - 1, GL_HEIGHT - 3, Color(120, 180, 255));
    return;
  }
  if (variant == 2) {
    GL_rain(it, GL_u8(speed + 30), scale);
    if (GL_rand(100) < 6) GL_fill(it, Color(160, 180, 255));
    return;
  }
  for (uint8_t y = 0; y < GL_HEIGHT - 1; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, y, GL_scale_color(GL_get(it, x, y + 1), 225));
  for (uint8_t x = 0; x < GL_WIDTH; x++) GL_draw(it, x, GL_HEIGHT - 1, GL_rand(100) < 20 ? GL_hsv(GL_rand(255), 255, 255) : Color::BLACK);
}

inline void GL_fountain(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run) {
  static GLParticle p[20];
  if (initial_run) { memset(p, 0, sizeof(p)); GL_fill(it, Color::BLACK); }
  GL_fade(it, 215);
  for (uint8_t i = 0; i < 20; i++) {
    if (p[i].life == 0 && GL_rand(100) < 5 + scale / 10) {
      p[i].x = 7.5f; p[i].y = 0; p[i].vx = GL_randf(-0.35f, 0.35f); p[i].vy = GL_randf(0.65f, 1.45f); p[i].hue = 135 + GL_rand(30); p[i].life = 255;
    }
    if (p[i].life) {
      p[i].x += p[i].vx * (0.4f + speed * 0.003f); p[i].y += p[i].vy * (0.3f + speed * 0.002f); p[i].vy -= 0.05f;
      if (p[i].x < 0 || p[i].x >= 16 || p[i].y < 0 || p[i].y >= 16) p[i].life = 0;
      else { GL_add(it, int(p[i].x), int(p[i].y), GL_hsv(p[i].hue, 160, p[i].life)); p[i].life = GL_qsub8(p[i].life, 7); }
    }
  }
}

inline void GL_leapers(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run) {
  GL_popcorn(it, speed, scale, initial_run);
  for (uint8_t x = 0; x < GL_WIDTH; x++) GL_add(it, x, 0, Color(20, 10, 0));
}

inline void GL_lumenjer(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_noise_palette(it, speed, scale, 9, 8);
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) if (((x + y + GL_now() / 100) % 7) == 0) GL_add(it, x, y, Color(255, 255, 180));
}

inline void GL_boiling(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_noise_palette(it, GL_u8(speed + 40), scale, 2, 6);
  for (uint8_t i = 0; i < 3; i++) GL_add(it, GL_rand(GL_WIDTH), GL_rand(GL_HEIGHT / 2), Color(255, 220, 120));
}

inline void GL_whirl(AddressableLight &it, uint8_t speed, uint8_t scale, bool multi) {
  float t = GL_now() * (0.001f + speed * 0.00002f);
  GL_fade(it, 185);
  for (uint8_t r = 0; r < 6; r++) {
    float a = t * 3.0f + r * 1.04f;
    int x = int(7.5f + cosf(a) * (2.0f + scale * 0.055f));
    int y = int(3.0f + r * 2.0f + sinf(a * 1.7f) * 1.2f);
    GL_line(it, 7, 0, x, y, multi ? GL_hsv(r * 42 + GL_now() / 30, 255, 180) : GL_heat_color(160 + r * 12));
  }
}

inline void GL_pool(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_noise_palette(it, speed, scale, 12, 7);
  float t = GL_now() * 0.001f;
  for (uint8_t y = 0; y < GL_HEIGHT; y++) for (uint8_t x = 0; x < GL_WIDTH; x++) {
    uint8_t sparkle = GL_u8(60 * sinf(x * 1.7f + y * 0.6f + t * 5.0f));
    GL_add(it, x, y, Color(sparkle / 2, sparkle, sparkle));
  }
}

inline void GL_oscillating(AddressableLight &it, uint8_t speed, uint8_t scale) {
  GL_fade(it, 190);
  float t = GL_now() * (0.001f + speed * 0.00002f);
  for (uint8_t i = 0; i < 8; i++) {
    int x = int(7.5f + sinf(t * (1.0f + i * 0.1f) + i) * 7.0f);
    int y = int(i * 2);
    Color c = GL_hsv(i * 32 + GL_now() / 20, 255, 255);
    GL_add(it, x, y, c);
    if (scale > 45) GL_add(it, x, y + 1, GL_scale_color(c, 110));
  }
}

inline void GL_spider(AddressableLight &it, uint8_t speed, uint8_t scale) {
  (void)scale;
  GL_fade(it, 180);
  float t = GL_now() * (0.0008f + speed * 0.000015f);
  int cx = int(7.5f + sinf(t * 2.0f) * 2.0f);
  int cy = int(7.5f + cosf(t * 1.7f) * 2.0f);
  for (uint8_t i = 0; i < 10; i++) {
    float a = t * 3.0f + i * 0.628f;
    int x = int(7.5f + cosf(a) * 8.0f);
    int y = int(7.5f + sinf(a) * 8.0f);
    GL_line(it, cx, cy, x, y, GL_hsv(i * 25 + GL_now() / 40, 255, 80));
  }
  GL_add(it, cx, cy, Color(255, 255, 255));
}


// 5x8 font from the original GyverLamp project: ASCII 0x20-0x7E + Cyrillic CP1251 0xC0-0xFF.
static const uint8_t GL_FONT_5X8[][5] = {
  {0x00, 0x00, 0x00, 0x00, 0x00},
  {0x00, 0x00, 0x6f, 0x00, 0x00},
  {0x00, 0x07, 0x00, 0x07, 0x00},
  {0x14, 0x7f, 0x14, 0x7f, 0x14},
  {0x00, 0x07, 0x04, 0x1e, 0x00},
  {0x23, 0x13, 0x08, 0x64, 0x62},
  {0x36, 0x49, 0x56, 0x20, 0x50},
  {0x00, 0x00, 0x07, 0x00, 0x00},
  {0x00, 0x1c, 0x22, 0x41, 0x00},
  {0x00, 0x41, 0x22, 0x1c, 0x00},
  {0x14, 0x08, 0x3e, 0x08, 0x14},
  {0x08, 0x08, 0x3e, 0x08, 0x08},
  {0x00, 0x50, 0x30, 0x00, 0x00},
  {0x08, 0x08, 0x08, 0x08, 0x08},
  {0x00, 0x60, 0x60, 0x00, 0x00},
  {0x20, 0x10, 0x08, 0x04, 0x02},
  {0x3e, 0x51, 0x49, 0x45, 0x3e},
  {0x00, 0x42, 0x7f, 0x40, 0x00},
  {0x42, 0x61, 0x51, 0x49, 0x46},
  {0x21, 0x41, 0x45, 0x4b, 0x31},
  {0x18, 0x14, 0x12, 0x7f, 0x10},
  {0x27, 0x45, 0x45, 0x45, 0x39},
  {0x3c, 0x4a, 0x49, 0x49, 0x30},
  {0x01, 0x71, 0x09, 0x05, 0x03},
  {0x36, 0x49, 0x49, 0x49, 0x36},
  {0x06, 0x49, 0x49, 0x29, 0x1e},
  {0x00, 0x36, 0x36, 0x00, 0x00},
  {0x00, 0x56, 0x36, 0x00, 0x00},
  {0x08, 0x14, 0x22, 0x41, 0x00},
  {0x14, 0x14, 0x14, 0x14, 0x14},
  {0x00, 0x41, 0x22, 0x14, 0x08},
  {0x02, 0x01, 0x51, 0x09, 0x06},
  {0x3e, 0x41, 0x5d, 0x49, 0x4e},
  {0x7e, 0x09, 0x09, 0x09, 0x7e},
  {0x7f, 0x49, 0x49, 0x49, 0x36},
  {0x3e, 0x41, 0x41, 0x41, 0x22},
  {0x7f, 0x41, 0x41, 0x41, 0x3e},
  {0x7f, 0x49, 0x49, 0x49, 0x41},
  {0x7f, 0x09, 0x09, 0x09, 0x01},
  {0x3e, 0x41, 0x49, 0x49, 0x7a},
  {0x7f, 0x08, 0x08, 0x08, 0x7f},
  {0x00, 0x41, 0x7f, 0x41, 0x00},
  {0x20, 0x40, 0x41, 0x3f, 0x01},
  {0x7f, 0x08, 0x14, 0x22, 0x41},
  {0x7f, 0x40, 0x40, 0x40, 0x40},
  {0x7f, 0x02, 0x0c, 0x02, 0x7f},
  {0x7f, 0x04, 0x08, 0x10, 0x7f},
  {0x3e, 0x41, 0x41, 0x41, 0x3e},
  {0x7f, 0x09, 0x09, 0x09, 0x06},
  {0x3e, 0x41, 0x51, 0x21, 0x5e},
  {0x7f, 0x09, 0x19, 0x29, 0x46},
  {0x46, 0x49, 0x49, 0x49, 0x31},
  {0x01, 0x01, 0x7f, 0x01, 0x01},
  {0x3f, 0x40, 0x40, 0x40, 0x3f},
  {0x0f, 0x30, 0x40, 0x30, 0x0f},
  {0x3f, 0x40, 0x30, 0x40, 0x3f},
  {0x63, 0x14, 0x08, 0x14, 0x63},
  {0x07, 0x08, 0x70, 0x08, 0x07},
  {0x61, 0x51, 0x49, 0x45, 0x43},
  {0x3c, 0x4a, 0x49, 0x29, 0x1e},
  {0x02, 0x04, 0x08, 0x10, 0x20},
  {0x00, 0x41, 0x7f, 0x00, 0x00},
  {0x04, 0x02, 0x01, 0x02, 0x04},
  {0x40, 0x40, 0x40, 0x40, 0x40},
  {0x00, 0x00, 0x03, 0x04, 0x00},
  {0x20, 0x54, 0x54, 0x54, 0x78},
  {0x7f, 0x48, 0x44, 0x44, 0x38},
  {0x38, 0x44, 0x44, 0x44, 0x20},
  {0x38, 0x44, 0x44, 0x48, 0x7f},
  {0x38, 0x54, 0x54, 0x54, 0x18},
  {0x08, 0x7e, 0x09, 0x01, 0x02},
  {0x0c, 0x52, 0x52, 0x52, 0x3e},
  {0x7f, 0x08, 0x04, 0x04, 0x78},
  {0x00, 0x44, 0x7d, 0x40, 0x00},
  {0x20, 0x40, 0x44, 0x3d, 0x00},
  {0x00, 0x7f, 0x10, 0x28, 0x44},
  {0x00, 0x41, 0x7f, 0x40, 0x00},
  {0x7c, 0x04, 0x18, 0x04, 0x78},
  {0x7c, 0x08, 0x04, 0x04, 0x78},
  {0x38, 0x44, 0x44, 0x44, 0x38},
  {0x7c, 0x14, 0x14, 0x14, 0x08},
  {0x08, 0x14, 0x14, 0x18, 0x7c},
  {0x7c, 0x08, 0x04, 0x04, 0x08},
  {0x48, 0x54, 0x54, 0x54, 0x20},
  {0x04, 0x3f, 0x44, 0x40, 0x20},
  {0x3c, 0x40, 0x40, 0x20, 0x7c},
  {0x1c, 0x20, 0x40, 0x20, 0x1c},
  {0x3c, 0x40, 0x30, 0x40, 0x3c},
  {0x44, 0x28, 0x10, 0x28, 0x44},
  {0x0c, 0x50, 0x50, 0x50, 0x3c},
  {0x44, 0x64, 0x54, 0x4c, 0x44},
  {0x00, 0x08, 0x36, 0x41, 0x41},
  {0x00, 0x00, 0x7f, 0x00, 0x00},
  {0x41, 0x41, 0x36, 0x08, 0x00},
  {0x04, 0x02, 0x04, 0x08, 0x04},
  {0x7E, 0x11, 0x11, 0x11, 0x7E},
  {0x7F, 0x49, 0x49, 0x49, 0x33},
  {0x7F, 0x49, 0x49, 0x49, 0x36},
  {0x7F, 0x01, 0x01, 0x01, 0x03},
  {0xE0, 0x51, 0x4F, 0x41, 0xFF},
  {0x7F, 0x49, 0x49, 0x49, 0x41},
  {0x77, 0x08, 0x7F, 0x08, 0x77},
  {0x41, 0x49, 0x49, 0x49, 0x36},
  {0x7F, 0x10, 0x08, 0x04, 0x7F},
  {0x7C, 0x21, 0x12, 0x09, 0x7C},
  {0x7F, 0x08, 0x14, 0x22, 0x41},
  {0x20, 0x41, 0x3F, 0x01, 0x7F},
  {0x7F, 0x02, 0x0C, 0x02, 0x7F},
  {0x7F, 0x08, 0x08, 0x08, 0x7F},
  {0x3E, 0x41, 0x41, 0x41, 0x3E},
  {0x7F, 0x01, 0x01, 0x01, 0x7F},
  {0x7F, 0x09, 0x09, 0x09, 0x06},
  {0x3E, 0x41, 0x41, 0x41, 0x22},
  {0x01, 0x01, 0x7F, 0x01, 0x01},
  {0x47, 0x28, 0x10, 0x08, 0x07},
  {0x1C, 0x22, 0x7F, 0x22, 0x1C},
  {0x63, 0x14, 0x08, 0x14, 0x63},
  {0x7F, 0x40, 0x40, 0x40, 0xFF},
  {0x07, 0x08, 0x08, 0x08, 0x7F},
  {0x7F, 0x40, 0x7F, 0x40, 0x7F},
  {0x7F, 0x40, 0x7F, 0x40, 0xFF},
  {0x01, 0x7F, 0x48, 0x48, 0x30},
  {0x7F, 0x48, 0x30, 0x00, 0x7F},
  {0x00, 0x7F, 0x48, 0x48, 0x30},
  {0x22, 0x41, 0x49, 0x49, 0x3E},
  {0x7F, 0x08, 0x3E, 0x41, 0x3E},
  {0x46, 0x29, 0x19, 0x09, 0x7F},
  {0x20, 0x54, 0x54, 0x54, 0x78},
  {0x3C, 0x4A, 0x4A, 0x49, 0x31},
  {0x7C, 0x54, 0x54, 0x28, 0x00},
  {0x7C, 0x04, 0x04, 0x0C, 0x00},
  {0xE0, 0x54, 0x4C, 0x44, 0xFC},
  {0x38, 0x54, 0x54, 0x54, 0x18},
  {0x6C, 0x10, 0x7C, 0x10, 0x6C},
  {0x44, 0x54, 0x54, 0x28, 0x00},
  {0x7C, 0x20, 0x10, 0x08, 0x7C},
  {0x78, 0x42, 0x24, 0x12, 0x78},
  {0x7C, 0x10, 0x28, 0x44, 0x00},
  {0x20, 0x44, 0x3C, 0x04, 0x7C},
  {0x7C, 0x08, 0x10, 0x08, 0x7C},
  {0x7C, 0x10, 0x10, 0x10, 0x7C},
  {0x38, 0x44, 0x44, 0x44, 0x38},
  {0x7C, 0x04, 0x04, 0x04, 0x7C},
  {0x7C, 0x14, 0x14, 0x14, 0x08},
  {0x38, 0x44, 0x44, 0x44, 0x00},
  {0x04, 0x04, 0x7C, 0x04, 0x04},
  {0x0C, 0x50, 0x50, 0x50, 0x3C},
  {0x30, 0x48, 0xFE, 0x48, 0x30},
  {0x44, 0x28, 0x10, 0x28, 0x44},
  {0x7C, 0x40, 0x40, 0x7C, 0xC0},
  {0x0C, 0x10, 0x10, 0x10, 0x7C},
  {0x7C, 0x40, 0x7C, 0x40, 0x7C},
  {0x7C, 0x40, 0x7C, 0x40, 0xFC},
  {0x04, 0x7C, 0x50, 0x50, 0x20},
  {0x7C, 0x50, 0x50, 0x20, 0x7C},
  {0x7C, 0x50, 0x50, 0x20, 0x00},
  {0x28, 0x44, 0x54, 0x54, 0x38},
  {0x7C, 0x10, 0x38, 0x44, 0x38},
  {0x08, 0x54, 0x34, 0x14, 0x7C},
};

inline const uint8_t *GL_font5x8(uint8_t code) {
  if (code >= 0x20 && code <= 0x7E) return GL_FONT_5X8[code - 0x20];
  if (code >= 0xC0) return GL_FONT_5X8[95 + (code - 0xC0)];
  return GL_FONT_5X8['?' - 0x20];
}

inline uint8_t GL_utf8_next_cp1251(const char *&p) {
  const uint8_t c = (uint8_t) *p++;
  if (c == 0) return 0;
  if (c < 0x80) {
    // Нормализуем часть типографики в простые символы 5x8.
    if (c < 0x20 || c > 0x7E) return '?';
    return c;
  }

  const uint8_t c2 = (uint8_t) *p;
  if (c == 0xD0 && c2) {
    p++;
    if (c2 == 0x81) return 0xC5;  // Ё -> Е
    if (c2 >= 0x90 && c2 <= 0xBF) return 0xC0 + (c2 - 0x90);
    return '?';
  }
  if (c == 0xD1 && c2) {
    p++;
    if (c2 == 0x91) return 0xE5;  // ё -> е
    if (c2 >= 0x80 && c2 <= 0x8F) return 0xF0 + (c2 - 0x80);
    return '?';
  }
  if (c == 0xE2 && c2) {
    const uint8_t c3 = (uint8_t) *(p + 1);
    if (c2 == 0x80 && c3) {
      p += 2;
      if (c3 == 0x93 || c3 == 0x94) return '-'; // – —
      if (c3 == 0xA6) return '.';               // …
      if (c3 == 0x9C || c3 == 0x9D || c3 == 0x98 || c3 == 0x99) return '"';
    }
  }
  return '?';
}

inline int GL_text_pixel_width(const char *msg) {
  if (!msg || !*msg) return 0;
  int w = 0;
  const char *p = msg;
  while (*p) {
    uint8_t code = GL_utf8_next_cp1251(p);
    if (code == 0) break;
    w += (code == ' ') ? 3 : 6;
  }
  return w;
}

inline void GL_draw_glyph5x8_text(AddressableLight &it, int ox, int oy, uint8_t code, Color c, uint8_t transform) {
  const uint8_t *glyph = GL_font5x8(code);
  for (uint8_t col = 0; col < 5; col++) {
    uint8_t bits = glyph[col];
    for (uint8_t row = 0; row < 8; row++) {
      if (bits & (1 << (7 - row))) GL_draw_text_transform(it, ox + col, oy + row, c, transform);
    }
  }
}

inline void GL_text(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run, const char *message, uint8_t transform = GL_TEXT_TRANSFORM_NONE) {
  static int offset;
  static uint32_t last;
  static char last_msg[100];

  const char *msg = (message && message[0]) ? message : "GYVER ESPHOME";
  if (strncmp(last_msg, msg, sizeof(last_msg) - 1) != 0) {
    strncpy(last_msg, msg, sizeof(last_msg) - 1);
    last_msg[sizeof(last_msg) - 1] = 0;
    initial_run = true;
  }

  int msg_width = GL_text_pixel_width(msg);
  if (msg_width <= 0) msg_width = 6;

  if (initial_run) {
    offset = GL_WIDTH;
    last = 0;
    GL_fill(it, Color::BLACK);
  }

  uint32_t now = GL_now();
  if (now - last > uint32_t(25 + (255 - speed))) {
    last = now;
    offset--;
    if (offset < -msg_width) offset = GL_WIDTH;
  }

  GL_fill(it, Color::BLACK);
  int cursor = offset;
  const char *p = msg;
  while (*p) {
    uint8_t code = GL_utf8_next_cp1251(p);
    if (code == 0) break;
    if (code == ' ') {
      cursor += 3;
      continue;
    }
    Color c = GL_hsv(uint8_t(scale * 2 + cursor * 7 + GL_now() / 30), 255, 255);
    GL_draw_glyph5x8_text(it, cursor, 4, code, c, transform);
    cursor += 6;
  }
}

inline void GL_draw_digit(AddressableLight &it, int ox, int oy, uint8_t d, Color c, uint8_t transform) {
  static const uint8_t digits[10][5] = {
    {7,5,5,5,7}, {2,6,2,2,7}, {7,1,7,4,7}, {7,1,7,1,7}, {5,5,7,1,1},
    {7,4,7,1,7}, {7,4,7,5,7}, {7,1,1,1,1}, {7,5,7,5,7}, {7,5,7,1,7}
  };
  for (uint8_t row = 0; row < 5; row++) {
    for (uint8_t col = 0; col < 3; col++) {
      if (digits[d % 10][row] & (1 << (2 - col))) {
        GL_draw_text_transform(it, ox + col, oy + row, c, transform);
      }
    }
  }
}

inline void GL_clock(AddressableLight &it, uint8_t hour, uint8_t minute, uint8_t scale, bool initial_run, uint8_t transform = 1) {
  (void)initial_run;
  GL_fade(it, 70);
  Color c1 = GL_hsv(uint8_t(scale * 2.55f), 180, 255);
  Color c2 = GL_hsv(uint8_t(scale * 2.55f + 80), 180, 255);
  GL_draw_digit(it, 4, 2, hour / 10, c1, transform); GL_draw_digit(it, 8, 2, hour % 10, c1, transform);
  GL_draw_digit(it, 4, 9, minute / 10, c2, transform); GL_draw_digit(it, 8, 9, minute % 10, c2, transform);
  if ((GL_now() / 500) & 1) { GL_draw_text_transform(it, 7, 7, Color(80, 80, 80), transform); GL_draw_text_transform(it, 8, 7, Color(80, 80, 80), transform); }
}

inline void GL_clock_fake(AddressableLight &it, uint8_t speed, uint8_t scale, bool initial_run, uint8_t transform = 1) {
  uint32_t seconds = GL_now() / 1000;
  GL_clock(it, (seconds / 60) % 24, seconds % 60, scale, initial_run, transform);
  (void)speed;
}

inline void GL_effect_dispatch(AddressableLight &it, uint8_t effect, uint8_t speed, uint8_t scale, bool initial_run) {
  switch (effect) {
    case 0: GL_white(it); break;
    case 1: GL_solid_color(it, scale); break;
    case 2: GL_color_change(it, speed); break;
    case 3: GL_madness(it, speed); break;
    case 4: GL_noise_palette(it, speed, scale, 1, 0); break;
    case 5: GL_noise_palette(it, speed, scale, 2, 0); break;
    case 6: GL_plasma(it, speed, scale); break;
    case 7: GL_rainbow_3d(it, speed, scale); break;
    case 8: GL_noise_palette(it, speed, scale, 10, 0); break;
    case 9: GL_noise_palette(it, speed, scale, 4, 0); break;
    case 10: GL_noise_palette(it, speed, scale, 5, 0); break;
    case 11: GL_ocean(it, speed, scale); break;
    case 12: GL_balls(it, speed, scale, initial_run, 7, false, false); break;
    case 13: GL_balls(it, speed, scale, initial_run, 5, true, false); break;
    case 14: GL_popcorn(it, speed, scale, initial_run); break;
    case 15: GL_spiro(it, speed, scale); break;
    case 16: GL_prismata(it, speed, scale); break;
    case 17: GL_smokeballs(it, speed, scale, false, initial_run); break;
    case 18: GL_flame(it, speed, scale, initial_run); break;
    case 19: GL_fire_variant(it, speed, scale, initial_run, 3); break;
    case 20: GL_noise_palette(it, speed, scale, 7, 1); break;
    case 21: GL_shadows(it, speed, scale); break;
    case 22: GL_dna(it, speed, scale); break;
    case 23: GL_butterflies(it, speed, scale, false, initial_run); break;
    case 24: GL_butterflies(it, speed, scale, false, initial_run); GL_add(it, 7, 7, Color(255, 30, 30)); break;
    case 25: GL_butterflies(it, speed, scale, false, initial_run); break;
    case 26: GL_butterflies(it, speed, scale, true, initial_run); break;
    case 27: GL_snakes(it, speed, scale, false, initial_run); break;
    case 28: GL_nexus(it, speed, scale); break;
    case 29: GL_spheres(it, speed, scale, 0); break;
    case 30: GL_noise_palette(it, speed, scale, 0, 4); break;
    case 31: GL_spheres(it, speed, scale, 3); break;
    case 32: GL_noise_palette(it, speed, scale, 9, 1); break;
    case 33: GL_spider(it, speed, scale); break;
    case 34: GL_spheres(it, speed, scale, 2); break;
    case 35: GL_spheres(it, speed, scale, 10); break;
    case 36: GL_spheres(it, speed, uint8_t((GL_now() / 80) % 100), 0); break;
    case 37: GL_rain_variant(it, speed, scale, 0, initial_run); break;
    case 38: GL_matrix(it, speed, initial_run); break;
    case 39: GL_fire_variant(it, speed, scale, initial_run, 0); break;
    case 40: GL_fire_variant(it, speed, scale, initial_run, 1); break;
    case 41: GL_fire_variant(it, speed, scale, initial_run, 2); break;
    case 42: GL_fire(it, speed, scale, initial_run); break;
    case 43: GL_whirl(it, speed, scale, false); break;
    case 44: GL_whirl(it, speed, scale, true); break;
    case 45: GL_noise_palette(it, speed, scale, 8, 1); break;
    case 46: GL_boiling(it, speed, scale); break;
    case 47: GL_rain_variant(it, speed, scale, 0, initial_run); break;
    case 48: GL_rain_variant(it, speed, scale, 3, initial_run); break;
    case 49: GL_pool(it, speed, scale); break;
    case 50: GL_pulse(it, speed, scale, 0); break;
    case 51: GL_pulse(it, speed, scale, 1); break;
    case 52: GL_pulse(it, speed, scale, 2); break;
    case 53: GL_oscillating(it, speed, scale); break;
    case 54: GL_fountain(it, speed, scale, initial_run); break;
    case 55: GL_butterflies(it, speed, scale, false, initial_run); break;
    case 56: GL_comets(it, speed, scale, initial_run, 1, 0); break;
    case 57: GL_comets(it, speed, scale, initial_run, 1, 1); break;
    case 58: GL_comets(it, speed, scale, initial_run, 2, 2); break;
    case 59: GL_comets(it, speed, scale, initial_run, 3, 2); break;
    case 60: GL_attract(it, speed, scale); break;
    case 61: GL_comets(it, speed, scale, initial_run, 3, 4); break;
    case 62: GL_comets(it, speed, scale, initial_run, 2, 4); break;
    case 63: GL_snakes(it, speed, scale, true, initial_run); break;
    case 64: GL_confetti(it, speed); break;
    case 65: GL_twinkles(it, speed, scale); break;
    case 66: GL_smokeballs(it, speed, scale, false, initial_run); break;
    case 67: GL_smokeballs(it, speed, scale, true, initial_run); break;
    case 68: GL_picasso(it, speed, scale); break;
    case 69: GL_waves(it, speed, scale); break;
    case 70: GL_sand(it, speed, scale, initial_run); break;
    case 71: GL_rings(it, speed, scale); break;
    case 72: GL_cube2d(it, speed, scale); break;
    case 73: GL_rain_variant(it, speed, scale, 1, initial_run); break;
    case 74: GL_rain_variant(it, speed, scale, 2, initial_run); break;
    case 75: GL_rain_variant(it, speed, scale, 3, initial_run); break;
    case 76: GL_rain(it, speed, scale); break;
    case 77: GL_snow(it, speed, scale); break;
    case 78: GL_starfall(it, speed, scale); break;
    case 79: GL_leapers(it, speed, scale, initial_run); break;
    case 80: GL_balls(it, speed, scale, initial_run, 10, false, false); break;
    case 81: GL_balls(it, speed, scale, initial_run, 10, true, false); break;
    case 82: GL_lumenjer(it, speed, scale); break;
    case 83: GL_balls(it, speed, scale, initial_run, 12, true, true); break;
    case 84: GL_rainbow_3d(it, speed, scale); break;
    case 85: GL_clock_fake(it, speed, scale, initial_run, GL_TEXT_TRANSFORM_VERTICAL_MIRROR); break;
    case 86: GL_text(it, speed, scale, initial_run, "GYVER ESPHOME", GL_TEXT_TRANSFORM_NONE); break;
    default: GL_rainbow_3d(it, speed, scale); break;
  }
}
