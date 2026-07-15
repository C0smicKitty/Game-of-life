#include "../include/Window.h"

// NORTH, NORTH_EAST, EAST, SOUTH_EAST, SOUTH, SOUTH_WEST, WEST, NORTH_WEST

offset direction[] = {{0, -1}, {1, -1}, {1, 0},  {1, 1},
                      {0, 1},  {-1, 1}, {-1, 0}, {-1, -1}};

Conway::Conway(int window_x, int window_y, int grid_size)
    : rows_(0), cols_(0), grid_current_(), grid_next_() {

  window_x_ = window_x;
  window_y_ = window_y;
  grid_size_ = grid_size;

  if (SDL_Init(SDL_INIT_VIDEO) == false) {
    goto ERROR;
  }

  SDL_CreateWindowAndRenderer("Conway's game of life", window_x_, window_y_, 0,
                              &window_, &render_);

  if (window_ == nullptr || render_ == nullptr) {
    goto ERROR;
  }

  keep_running_ = true;
  return;

ERROR:
  std::printf("Failed to start SDL. ERROR: %s\n", SDL_GetError());
  return;
}

void Conway::Setup() {
  LoadSprite();
  rows_ = window_y_ / grid_size_;
  cols_ = window_x_ / grid_size_;

  grid_current_ =
      std::vector<std::vector<bool>>(rows_, std::vector<bool>(cols_, false));
  grid_next_ =
      std::vector<std::vector<bool>>(rows_, std::vector<bool>(cols_, false));

  if (seed_ == 0) {
    Seed();
  } else {
    RandomSeed(seed_);
  }

  is_paused_ = false;
  generation_interval_ = 200;
}

void Conway::LoadSprite() {

  SDL_Surface *temp = SDL_LoadPNG("assets/cell.png");
  if (temp == nullptr) {
    std::printf("Failed to load sprite. Error: %s", SDL_GetError());
    return;
  }
  cell_sprite = SDL_CreateTextureFromSurface(render_, temp);
  SDL_DestroySurface(temp);
}

void Conway::Seed() {

  // blinker for now
  int middle_col = cols_ / 2;
  int middle_row = rows_ / 2;

  grid_current_[middle_row - 1][middle_col] = true;
  grid_current_[middle_row][middle_col] = true;
  grid_current_[middle_row + 1][middle_col] = true;
}

void Conway::RandomSeed(int seed_value) {
  std::mt19937 engine(seed_value);
  std::bernoulli_distribution dist(0.2);

  for (int y = 0; y < grid_current_.size(); y++) {
    for (int x = 0; x < grid_current_[y].size(); x++) {
      grid_current_[y][x] = dist(engine);
    }
  }
}

void Conway::Run() {
  Setup();

  double accumulator = 0.0;
  Uint32 last_time = SDL_GetTicks();

  while (keep_running_) {
    Uint32 current_time = SDL_GetTicks();
    Uint32 delta = current_time - last_time;
    last_time = current_time;

    Input();

    if (!is_paused_) {
      accumulator += delta;

      while (accumulator >= generation_interval_) {
        Update();
        accumulator -= generation_interval_;
      }
    }

    Render();

    SDL_Delay(1);
  }
}

void Conway::Input() {
  SDL_Event e;

  while (SDL_PollEvent(&e)) {
    if (e.type == SDL_EVENT_QUIT) {
      keep_running_ = false;
    }

    if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) {
      switch (e.key.key) {
      case SDLK_SPACE: {
        is_paused_ = !is_paused_;
      } break;

      case SDLK_W:
        if (is_paused_) {
          Update();
        }
        break;

      case SDLK_D: {
        if (generation_interval_ <= 300 && generation_interval_ >= 60 &&
            !is_paused_)
          generation_interval_ += 20;
      } break;
      case SDLK_A: {
        if (generation_interval_ <= 300 && generation_interval_ >= 60 &&
            !is_paused_)
          generation_interval_ -= 20;
      } break;

      case SDLK_Q: {
        keep_running_ = false;
      } break;
      }
    }
  }
}

void Conway::Update() {
  for (int y = 0; y < grid_current_.size(); y++) {
    for (int x = 0; x < grid_current_[y].size(); x++) {
      int living_count = 0;
      for (int i = 0; i < 8; i++) {
        int neighbor_cell_y = y + direction[i].dy;
        int neighbor_cell_x = x + direction[i].dx;

        if (neighbor_cell_x < 0 || neighbor_cell_x > cols_ - 1 ||
            neighbor_cell_y < 0 || neighbor_cell_y > rows_ - 1) {
          continue;
        } else {
          if (grid_current_[neighbor_cell_y][neighbor_cell_x]) {
            living_count++;
          }
        }
      }
      if (grid_current_[y][x]) {
        if (living_count < 2) {
          grid_next_[y][x] = false;
        } else if (living_count <= 3) {
          grid_next_[y][x] = true;
        } else // (living_count >= 4)
          grid_next_[y][x] = false;
      } else {
        if (living_count == 3) {
          grid_next_[y][x] = true;
        } else {
          grid_next_[y][x] = false;
        }
      }
    }
  }
  std::swap(grid_current_, grid_next_);
}

void Conway::Render() {
  SDL_SetRenderDrawColor(render_, 0, 0, 0, 255);
  SDL_RenderClear(render_);

  DrawGrid();
  RenderCells();

  SDL_RenderPresent(render_);
}

void Conway::DrawGrid() {
  SDL_SetRenderDrawColor(render_, 255, 255, 255, 255);
  for (int x = 0; x < window_x_ / grid_size_; x++) {
    SDL_RenderLine(render_, x * grid_size_, 0, x * grid_size_, window_y_);
  }
  for (int y = 0; y < window_y_ / grid_size_; y++) {
    SDL_RenderLine(render_, 0, y * grid_size_, window_x_, y * grid_size_);
  }
}

void Conway::RenderCells() {
  for (int y = 0; y < grid_current_.size(); y++) {
    for (int x = 0; x < grid_current_[y].size(); x++) {
      if (grid_current_[y][x]) {

        if (cell_sprite != nullptr) {
          SDL_FRect srcRect = {.x = 0, .y = 0, .w = 32, .h = 32};
          SDL_FRect desRect = {.x = (float)x * grid_size_,
                               .y = (float)y * grid_size_,
                               .w = (float)grid_size_,
                               .h = (float)grid_size_};

          SDL_RenderTexture(render_, cell_sprite, nullptr, &desRect);
        } else {

          SDL_SetRenderDrawColor(render_, 0, 255, 255, 255);

          SDL_FRect cell = {.x = (float)x * grid_size_,
                            .y = (float)y * grid_size_,
                            .w = (float)grid_size_,
                            .h = (float)grid_size_};

          SDL_RenderFillRect(render_, &cell);
        }
      }
    }
  }
}

void Conway::Exit() {
  SDL_DestroyRenderer(render_);
  SDL_DestroyWindow(window_);

  SDL_Quit();
}
