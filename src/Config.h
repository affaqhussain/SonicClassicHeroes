#ifndef CONFIG_H
#define CONFIG_H

// All tuning constants live inside one class, so the project has no global variables.
class Config
{
public:
    static const int SCREEN_W = 1200;
    static const int SCREEN_H = 896;       // 14 rows x 64 px
    static const int TILE = 64;
    static const int ROWS = 14;
    static const int FPS = 60;

    static const int START_HP = 3;
    static const int MAX_HP = 6;
    static const int INVINCIBLE_FRAMES = FPS;        // 1 second after a hit
    static const int BOOST_FRAMES = 15 * FPS;        // special boost / cheat duration
    static const int FLIGHT_FRAMES = 7 * FPS;        // Tails
    static const int FLIGHT_BONUS_FRAMES = 4 * FPS;  // Tails + boost

    // Change to 0.75f if the window is too tall for your screen (e.g. 1366x768 laptops).
    static float windowScale() { return 1.0f; }
};

#endif
