#include "raylib.h"
#include <cmath>
#include <cstdlib>

const int Height = 1000;
const int Width = 1200;
const int MAX_PARTICLES = 500;

class Particle {
public:
  Vector2 pos;
  Vector2 vel;
  float life;
  float maxLife;
  Color color;
};

Particle particles[MAX_PARTICLES];
int ParticleCount = 0;

int main() {
  InitWindow(Width, Height, "Particle");
  RenderTexture particleLayer = LoadRenderTexture(Width, Height);
  Texture background = LoadTexture("background.png");
  
  SetTargetFPS(60);
  while (!WindowShouldClose()) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
      for (int i = 0; i < 20; i++) {
        if (ParticleCount < MAX_PARTICLES) {
          Particle &p = particles[ParticleCount];

          p.pos = GetMousePosition();
          p.vel.x = (float)(rand() % 11 - 5);
          p.vel.y = (float)(rand() % 11 - 5);
          p.life = 60.0f;
          p.color = (Color){(unsigned char)(rand() % 255),
                            (unsigned char)(rand() % 255), 255, 255};
          ParticleCount++;
        }
      }
    }
    // 更新逻辑
    for (int i = 0; i < ParticleCount; i++) {
      particles[i].pos.x += particles[i].vel.x;
      particles[i].pos.y += particles[i].vel.y;

      particles[i].vel.y += 0.2f;
      particles[i].life -= 1.0f;
    }
    for (int i = ParticleCount - 1; i >= 0; i--) {
      if (particles[i].life <= 0) {
        particles[i] = particles[ParticleCount - 1];
        ParticleCount--;
      }
    }
    BeginTextureMode(particleLayer);
      DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.1f));
      for (int i = 0; i < ParticleCount; i++) {
        DrawCircle((int)particles[i].pos.x, (int)particles[i].pos.y, 3,
                   particles[i].color);
      }
    EndTextureMode();
    BeginDrawing();
      ClearBackground(BLACK);
      DrawTexturePro(background,(Rectangle){0,0,(float)background.width,(float)background.height},(Rectangle){0,0,Width,Height},(Vector2){0,0},0,WHITE);
      DrawTextureRec(particleLayer.texture, (Rectangle){0,0,Width,-Height}, (Vector2){0,0}, WHITE);
    EndDrawing();
  }
  
  UnloadTexture(background);
  UnloadRenderTexture(particleLayer);
  CloseWindow();
  return 0;
}
