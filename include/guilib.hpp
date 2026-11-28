#pragma once

#include <cstdlib>
#include <print>
#include <raylib.h>
#include <string>
#include <string_view>

namespace gui {
  // Window Class
  class Window {
  private:
    int monitor = GetCurrentMonitor();

  public:
    // Constructor
    Window(int width, int height, const char* title) {
      if (IsWindowReady()) {
        std::println(stderr, "\033[31m[GUI Warning] Attempted to open multiple windows. Must only be one [gui::Window]\033[0m");
        exit(EXIT_FAILURE);
      }

      InitWindow(width, height, title);
      SetTargetFPS(60);
    }
    // Deconstructor
    ~Window() {
      CloseWindow();
    }

    class Renderer {
    private:
    public:
      Renderer(Color background) {
        BeginDrawing();
        ClearBackground(background);
      }
      ~Renderer() {
        EndDrawing();
      }
    }; // Renderer

    [[nodiscard]] Renderer startRender(Color background = RAYWHITE) const {
      return Renderer{background};
    } // making Renderer's object into Window's member
    
    // Window Toggling Methods
    void ToggleFullscreen() { ::ToggleFullscreen(); }
    void ToggleBorderless() { ToggleBorderlessWindowed(); }
    void Maximize() { MaximizeWindow(); }
    void Minimize() { MinimizeWindow(); }
    void RestoreWindow() { ::RestoreWindow(); }

    // Setter Methods
    void setIcon(const std::string_view path) {
      const std::string null_terminated_path{path};
      Image icon = LoadImage(null_terminated_path.c_str());
      SetWindowIcon(icon);
      UnloadImage(icon);
    }
    void setPosition(int x, int y) { SetWindowPosition(x, y); }
    void setSize(int x, int y) { SetWindowSize(x, y); }

    // booleans
    bool isOpen() const { return !WindowShouldClose(); }

    // Interger Type
    int width() const { return GetScreenWidth(); }
    int height() const { return GetScreenHeight(); }
    int centerX() const { return GetScreenWidth() / 2; }
    int centerY() const { return GetScreenHeight() / 2; }
    int monitorWidth() const { return GetMonitorWidth(monitor); }
    int monitorHeight() const { return GetMonitorHeight(monitor); }

    
  }; // Window

  // Button Class
  class Button {
  private:
    Rectangle bounds;
    std::string text {};
    bool isHovered {false};
    int fontSize = 20;
    Color colorIdle = RAYWHITE;
    Color colorHover = LIGHTGRAY;
    Color colorBorder = DARKGRAY;
    Color colorText = BLACK;

  public:
    Button(float x, float y, float width, float height, const std::string_view text_param)
      : bounds {x, y, width, height}, text(text_param) {}

    ~Button() {}

    // Methods
    // Returns true only on the exact frame the button is clicked
    [[nodiscard]] bool update() {
      isHovered = CheckCollisionPointRec(GetMousePosition(), bounds);

      // MOUSE_BUTTON_LEFT is defined by Raylib
      return isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    }

    void setFontSize(int size) { fontSize = size; }
    void setColors(Color idle, Color hover, Color border, Color text) {
      colorIdle = idle;
      colorHover = hover;
      colorBorder = border;
      colorText = text;
    }

    void draw() const {
      // Swap colors based on hover state
      Color bg_color = isHovered ? colorHover : colorIdle;

      // Draw background and a clean border
      DrawRectangleRec(bounds, bg_color);
      DrawRectangleLinesEx(bounds, 2.0f, colorBorder);

      // Calculate text centering
      int text_width = MeasureText(text.c_str(), fontSize);

      float text_x = bounds.x + (bounds.width - text_width) / 2.0f;
      float text_y = bounds.y + (bounds.height - fontSize) / 2.0f;

      DrawText(text.c_str(), static_cast<int>(text_x), static_cast<int>(text_y), fontSize, colorText);
    }
  }; // Button

  // Texture || Texture2D Class
  class Texture {
  private:
    Texture2D _texture {};

  public:
    explicit Texture(const char* path) {
      _texture = LoadTexture(path);
    }

    // Move-only: prevent accidental double-free
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept : _texture(other._texture) {
      other._texture.id = 0;
    }

    Texture& operator=(Texture&& other) noexcept {
      if (this != &other) {
        if (_texture.id) UnloadTexture(_texture);
        _texture = other._texture;
        other._texture.id = 0;
      }
      return *this;
    }

    ~Texture() { if (_texture.id) UnloadTexture(_texture); }

    void display(int x, int y, Color tint) const {
      DrawTexture(_texture, x, y, tint);
    }
    void display(Vector2 position, Color tint) const {
      DrawTextureV(_texture, position, tint);
    }
    void display(Vector2 position, float rotation, float scale, Color tint) const {
      DrawTextureEx(_texture, position, rotation, scale, tint); 
    }
    void display(Rectangle rec, Vector2 position, Color tint) const {
      DrawTextureRec(_texture, rec, position, tint); 
    }
    void display(Rectangle srcrec, Rectangle dstrec, Vector2 origin, float rotation, Color tint) const {
      DrawTexturePro(_texture, srcrec, dstrec, origin, rotation, tint); 
    }
    void display(NPatchInfo nPatchInfo, Rectangle dstrec, Vector2 origin, float rotation, Color tint) const {
      DrawTextureNPatch(_texture, nPatchInfo, dstrec, origin, rotation, tint);
    }
  }; // Texture || Texture2D Class
  using Texture2D = Texture;

  class Shape {
  public:
    void circle(int centerX, int centerY, float radius, Color color) {
      DrawCircle(centerX, centerY, radius, color);
    }
  };



} // namespace 

