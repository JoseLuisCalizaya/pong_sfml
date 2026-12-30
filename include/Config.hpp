#pragma once

namespace config {
    inline constexpr unsigned int WINDOW_WIDTH = 800;
    inline constexpr unsigned int WINDOW_HEIGHT = 600;
    inline constexpr unsigned int FRAME_RATE_LIMIT = 60;

    inline constexpr float PADDLE_WIDTH = 14.f;
    inline constexpr float PADDLE_HEIGHT = 90.f;
    inline constexpr float PADDLE_MARGIN = 32.f;
    inline constexpr float PADDLE_SPEED = 420.f;
    inline constexpr float BALL_RADIUS = 10.f;
    inline constexpr float BALL_SPEED = 320.f;
    inline constexpr float BALL_SPEED_UP = 1.06f;
    inline constexpr float BALL_MAX_SPEED = 680.f;
    inline constexpr float BALL_MAX_BOUNCE_ANGLE = 1.0472f; // 60 grados
    inline constexpr float BALL_SERVE_ANGLE = 0.5236f;      // 30 grados

    inline constexpr float CENTER_LINE_WIDTH = 4.f;
    inline constexpr float DASH_HEIGHT = 18.f;
    inline constexpr float DASH_GAP = 14.f;

    inline constexpr int WINNING_SCORE = 5;
    inline constexpr float MAX_DELTA_TIME = 0.05f;
}
