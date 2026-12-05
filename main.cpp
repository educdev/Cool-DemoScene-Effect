#include "formules.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <format>
#include <math.h>
#include <raylib.h>
#include <vector>
using namespace std;
#define MAX_STARS 400
#define INTERATIONS 300
float angle_tunel = 0.0f;
float angle_xor = 0.0f;
Vector3D stars[MAX_STARS];
void xorfrac_effect1(Color *pixels, int wid, int hei, int interation,
                     float zoom) {
  for (int y = 0; y < hei; y++) {
    for (int x = 0; x < wid; x++) {
      Color xorcol;
      int cx = x - (wid / 2);
      int cy = y - (hei / 2);
      float zx = cx * cos(angle_xor) - cy * sin(angle_xor);
      float zy = cx * sin(angle_xor) + cy * cos(angle_xor);
      int calc =
          (((int)(zx / zoom) + interation) ^ ((int)(zy / zoom) + interation));

      int valor = (calc + interation) & 255;

      xorcol.r = valor;

      xorcol.g = valor >> 2;

      xorcol.b = valor;

      xorcol.a = 255;

      pixels[(y * wid) + x] = xorcol;
    }
  }
  angle_xor += 0.01f;
}
void tunel_effect2(Color *pixels, int wid, int hei, float desloc_z,
                   float desloc_ang, int olh_x, int olh_y) {
  int centerX = (wid / 2) + olh_x;
  int centerY = (hei / 2) + olh_y;
  for (int y = 0; y < hei; y++) {
    for (int x = 0; x < wid; x++) {
      Color xorcol;
      int cx = x - centerX;
      int cy = y - centerY;
      float r = sqrt((cx * cx) + (cy * cy));
      if (r == 0)
        r = 1;
      angle_tunel = (atan2(cy, cx) + PI) / PI * 2;
      float c1 = wid / 2.0f;
      int c2 = 2;
      int u = (int)(((wid / (r * 2)) * 16) + desloc_z) % 32;
      int v = (int)(angle_tunel * 8 * 32 + desloc_ang) % 32;
      int tunval = (u ^ v) * 4;
      xorcol.r = tunval >> 1;

      xorcol.g = tunval >> 3;

      xorcol.b = tunval << 1;

      xorcol.a = 255;

      pixels[(y * wid) + x] = xorcol;
    }
  }
}

void starfield(int wid, int hei) {
  for (int i = 0; i < MAX_STARS; i++) {
    stars[i].z -= 10;
    if (stars[i].z <= 1 || project_3d(stars[i], 240, wid, hei).x < 0 ||
        project_3d(stars[i], 240, wid, hei).x >= wid ||
        project_3d(stars[i], 240, wid, hei).y < 0 ||
        project_3d(stars[i], 240, wid, hei).y >= hei) {
      stars[i].z = (rand() % 1000) + 1;
      stars[i].x = (rand() % wid) - wid / 2;
      stars[i].y = (rand() % hei) - hei / 2;
    }
    int size = size_calc(1, stars[i].z, 240);
    if (size < 1)
      size = 1;
    DrawRectangle(project_3d(stars[i], 240, wid, hei).x,
                  project_3d(stars[i], 240, wid, hei).y, size, size, WHITE);
  }
}
Vector3D vertices[] = {{-80, -80, -80}, {80, -80, -80}, {80, 80, -80},
                       {-80, 80, -80},  {-80, -80, 80}, {80, -80, 80},
                       {80, 80, 80},    {-80, 80, 80}};
int arestas[][2] = {{0, 1}, {1, 2}, {2, 3}, {3, 0}, {4, 5}, {5, 6},
                    {6, 7}, {7, 4}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
void mandelbrot(Color *pixels, int WID, int HEI, float c_x, float c_y,
                float zoom) {
  double aspect = (double)WID / (double)HEI;
  double shi = GetTime() * 2.0;
#pragma omp parallel for schedule(dynamic, 8) collapse(2)
  for (int y = 0; y < HEI; y++) {
    for (int x = 0; x < WID; x++) {
      double x0 = c_x + (x - (WID / 2)) * (zoom / WID) * aspect;
      double y0 = c_y + (y - (HEI / 2)) * (zoom / HEI);
      int interations = Mandelbrot_Calc(x0, y0, INTERATIONS);
      double t = (double)interations / INTERATIONS;
      float _2PI = PI * 2;
      Color final;
      if (interations == INTERATIONS) {
        final = BLACK;
      } else {
        double frequencia = 20.0 * t;
        final = (Color){
            (uint8_t)((cos(frequencia + shi + 0.0) * 0.5 + 0.5) * 255),
            (uint8_t)((cos(frequencia + shi + 2.1) * 0.5 + 0.5) * 255),
            (uint8_t)((cos(frequencia + shi + 4.2) * 0.5 + 0.5) * 255), 255};
      }
      pixels[(y * WID) + x] = final;
    }
  }
}
float tempo = 0.0f;
void plasma(Color *pixels, int WID, int HEI) {
  tempo += GetFrameTime() * 2.0f;
#pragma omp parallel for schedule(dynamic, 8) collapse(2)
  for (int y = 0; y < HEI; y++) {
    for (int x = 0; x < WID; x++) {
      double v1 = sin((x / 16.0) + tempo);
      double v2 = sin((y / 8.0) + (tempo * 2));
      double v3 = sin(((x + y) / 16.0) + tempo);
      float cx = x - ((float)WID / 2.0f);
      float cy = y - ((float)HEI / 2.0f);
      double v4 = sin((sqrt((cx * cx) + (cy * cy)) / 8.0) - tempo);
      float total = v1 + v2 + v3 + v4;
      float intensidade = (total + 4.0f) / 8.0f;
      float ciclo = intensidade * 3.0f;
      uint8_t r, g, b;
      r = (uint8_t)((0.5f + 0.5f * cos((ciclo) * 2.0 * PI)) * 255.0f);
      g = (uint8_t)((0.5f + 0.5f * cos((ciclo + 0.66f) * 2.0 * PI)) * 255.0f);
      b = (uint8_t)((0.5f + 0.5f * cos((ciclo + 1.33f) * 2.0 * PI)) * 255.0f);
      pixels[((int)y * WID) + (int)x] = (Color){r, g, b, 255};
    }
  }
}
int main() {
  SetConfigFlags(FLAG_FULLSCREEN_MODE);
  InitWindow(GetScreenWidth(), GetScreenHeight(), "Super cool demoscene");
  SetTargetFPS(60);
  int w = GetScreenWidth();
  int h = GetScreenHeight();
  Image demoscene_img = GenImageColor(w, h, WHITE);
  Image mandelbrot_img = GenImageColor(480, 270, WHITE);
  Image plasma_img = GenImageColor(640, 360, WHITE);
  Texture textura = LoadTextureFromImage(demoscene_img);
  Texture textura_mandel = LoadTextureFromImage(mandelbrot_img);
  Texture textura_plasma = LoadTextureFromImage(plasma_img);
  bool xorfrac, tunel, starfieldd, mandelbrott, plasmaa;
  int frames = 0;
  int interation = 0;
  float zoom = 1.0f;
  float velocidade = 0.02f;
  float desloc_z = 0.0f;
  float desloc_ang = 0;
  int olh_x = 0;
  int olh_y = 0;
  for (int i = 0; i < MAX_STARS; i++) {
    stars[i].z = (rand() % 1000) + 1;
    stars[i].x = (rand() % w) - (w / 2);
    stars[i].y = (rand() % h) - (h / 2);
  }
  float cube_angle = 0.0f;
  float zoom_mandel = 3.0f;
  float c_x = -0.5f;
  float c_y = 0.0f;
  while (!WindowShouldClose()) {
    float speed_mandel = 0.5f * zoom_mandel * GetFrameTime();
    float zoom_fact = 1.0f + (1.5 * GetFrameTime());
    Color *pixels = (Color *)demoscene_img.data;
    Color *pixels2 = (Color *)mandelbrot_img.data;
    Color *pixels3 = (Color *)plasma_img.data;
    BeginDrawing();
    ClearBackground(BLACK);

    interation += 2;
    if (frames < 60 * 10) {
      xorfrac = true;
    } else {
      xorfrac = false;
    }
    if (frames >= (60 * 10) && frames < (60 * 10) * 2) {
      tunel = true;
    } else {
      tunel = false;
    }
    if (frames >= (60 * 10) * 2 && frames < (60 * 10) * 4) {
      starfieldd = true;
    } else {
      starfieldd = false;
    }
    if (frames >= (60 * 10) * 4 && frames < (60 * 10) * 6) {
      mandelbrott = true;
    } else {
      mandelbrott = false;
    }
    if (frames >= (60 * 10) * 6 && frames < (60 * 10) * 7) {
      plasmaa = true;
    } else {
      plasmaa = false;
    }
    if (frames >= (60 * 10) * 7) {
      break;
    }
    if (frames == 60 * 10) {
      interation = 0;
    }

    if (xorfrac == true) {

      zoom += velocidade;
      if (zoom > 2.5 || zoom < 0.5) {
        velocidade = -velocidade;
      }
      xorfrac_effect1(pixels, w, h, interation, zoom);
      UpdateTexture(textura, pixels);
      DrawTexture(textura, 0, 0, WHITE);
      DrawText("ROTO ZOOMER, XOR FRACTAL", 10, h - 25, 20, WHITE);
    }
    if (tunel == true) {

      tunel_effect2(pixels, w, h, desloc_z, desloc_ang, olh_x, olh_y);
      UpdateTexture(textura, pixels);
      DrawTexture(textura, 0, 0, WHITE);
      if (IsKeyDown(KEY_W)) {
        olh_y += 20;
      }
      if (IsKeyDown(KEY_S)) {
        olh_y -= 20;
      }
      if (IsKeyDown(KEY_A)) {
        olh_x += 20;
      }
      if (IsKeyDown(KEY_D)) {
        olh_x -= 20;
      }
      DrawText("TUNEL EFFECT, XOR FRACTAL", 10, h - 25, 20, WHITE);
    }
    if (starfieldd == true) {
      starfield(w, h);
      for (int abu = 0; abu < 12; abu++) {
        Vector3D p1 = vertices[arestas[abu][0]];
        Vector3D p2 = vertices[arestas[abu][1]];
        Vector3D rot1 = rot_Y(rot_X(p1, cube_angle), cube_angle);
        Vector3D rot2 = rot_Y(rot_X(p2, cube_angle), cube_angle);
        rot1.z += 250;
        rot2.z += 250;
        DrawLine(project_3d(rot1, 240, w, h).x, project_3d(rot1, 240, w, h).y,
                 project_3d(rot2, 240, w, h).x, project_3d(rot2, 240, w, h).y,
                 WHITE);
      }
      DrawText("STARFIELD EFFECT+3D CUBE", 10, h - 25, 20, WHITE);
    }
    if (mandelbrott == true) {
      if (IsKeyDown(KEY_UP)) {
        zoom_mandel /= zoom_fact;
      }
      if (IsKeyDown(KEY_DOWN)) {
        zoom_mandel *= zoom_fact;
      }
      if (IsKeyDown(KEY_W)) {
        c_y -= speed_mandel;
      }
      if (IsKeyDown(KEY_S)) {
        c_y += speed_mandel;
      }
      if (IsKeyDown(KEY_A)) {
        c_x -= speed_mandel;
      }
      if (IsKeyDown(KEY_D)) {
        c_x += speed_mandel;
      }
      mandelbrot(pixels2, 480, 270, c_x, c_y, zoom_mandel);
      UpdateTexture(textura_mandel, pixels2);
      DrawTexturePro(textura_mandel, (Rectangle){0.0f, 0.0f, 480.0f, 270.0f},
                     (Rectangle){0.0f, 0.0f, (float)w, (float)h},
                     (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
      DrawText("MANDELBROT ZOOM, WASD DOWN UP", 10, h - 25, 20, WHITE);
    }
    if (plasmaa == true) {

      plasma(pixels3, 640, 360);
      UpdateTexture(textura_plasma, pixels3);
      DrawTexturePro(textura_plasma, (Rectangle){0.0f, 0.0f, 640.0f, 360.0f},
                     (Rectangle){0.0f, 0.0f, (float)w, (float)h},
                     (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
      DrawText("PLASMA EFFECT", 10, h - 25, 20, WHITE);
    }
    DrawFPS(10, 10);
    desloc_z += 0.5f;
    cube_angle += 0.05f;
    frames++;

    EndDrawing();
  }

  CloseWindow();
  return 0;
}