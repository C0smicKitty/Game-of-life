#pragma once

#include <SDL3/SDL.h>
#include <cstdio>
#include <random>
#include <vector>

struct offset {
  int dx;
  int dy;
};

typedef enum DIRECTIONS {
  NORTH,
  NORTH_EAST,
  EAST,
  SOUTH_EAST,
  SOUTH,
  SOUTH_WEST,
  WEST,
  NORTH_WEST
} DIRECTIONS;

class Conway {

private:
  // Window stuff
  SDL_Window *window_ = nullptr;
  SDL_Renderer *render_ = nullptr;
  SDL_Texture *cell_sprite = nullptr;

  int window_x_ = 1024;
  int window_y_ = 768;
  int grid_size_ = window_x_ / 32;
  bool keep_running_ = 0;

  Uint32 generation_interval_ = 200;
  bool is_paused_ = 0;
  int seed_ = 0;

  // Active grid
  std::vector<std::vector<bool>> grid_current_;
  // Prep grid
  std::vector<std::vector<bool>> grid_next_;

  int rows_;
  int cols_;

  void Input();
  void Update();
  void Render();
  void Seed();

  void RenderCells();
  void DrawGrid();
  void LoadSprite();

  void RandomSeed(int seed_value);

public:
  Conway(int window_x = 1024, int window_y_ = 768, int grid_size = 32);

  void Setup();
  void Run();
  void Exit();

  void SetSeed(int seed) { seed_ = seed; }

  ~Conway() { Exit(); }
};
