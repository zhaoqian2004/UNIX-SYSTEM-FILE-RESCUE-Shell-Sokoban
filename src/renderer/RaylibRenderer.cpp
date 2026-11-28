#ifdef LOAD_AND_LOCK_USE_RAYLIB

#include "RaylibRenderer.h"

#include "../game/GameLogic.h"
#include "../input/RaylibInputHandler.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <raylib.h>
#include <sstream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace
{
    constexpr int kWindowWidth = 1280;
    constexpr int kWindowHeight = 900;
    constexpr int kSpriteRows = 3;
    constexpr int kSpriteColumns = 6;
    constexpr float kHorizontalPadding = 32.0f;
    constexpr float kTopPadding = 120.0f;
    constexpr float kBottomPadding = 120.0f;

    float GetHudScale()
    {
        return std::clamp(std::min(
            static_cast<float>(GetScreenWidth()) / static_cast<float>(kWindowWidth),
            static_cast<float>(GetScreenHeight()) / static_cast<float>(kWindowHeight)),
            0.5f,
            1.0f);
    }

    int ScaleHudSize(int size, float scale, int minimum)
    {
        return std::max(minimum, static_cast<int>(std::round(static_cast<float>(size) * scale)));
    }

    std::string FindSpriteSheetPath()
    {
        const fs::path candidates[] =
        {
            "sprites.png",
            "./sprites.png",
            "../sprites.png",
            "../../sprites.png"
        };

        for (const fs::path& candidate : candidates)
        {
            if (fs::exists(candidate) && fs::is_regular_file(candidate))
            {
                return candidate.string();
            }
        }

        return candidates[0].string();
    }

    std::string FindWindowIconPath()
    {
        const fs::path candidates[] =
        {
            "L&L.png",
            "./L&L.png",
            "../L&L.png",
            "../../L&L.png"
        };

        for (const fs::path& candidate : candidates)
        {
            if (fs::exists(candidate) && fs::is_regular_file(candidate))
            {
                return candidate.string();
            }
        }

        return std::string();
    }

    float Clamp01(float value)
    {
        return std::clamp(value, 0.0f, 1.0f);
    }

    float EaseOutCubic(float value)
    {
        const float t = 1.0f - Clamp01(value);
        return 1.0f - (t * t * t);
    }

    float EaseInOutSine(float value)
    {
        return -(std::cos(3.14159265f * Clamp01(value)) - 1.0f) * 0.5f;
    }

    Color LerpColor(Color from, Color to, float amount)
    {
        const float t = Clamp01(amount);
        return Color
        {
            static_cast<unsigned char>(from.r + static_cast<int>((to.r - from.r) * t)),
            static_cast<unsigned char>(from.g + static_cast<int>((to.g - from.g) * t)),
            static_cast<unsigned char>(from.b + static_cast<int>((to.b - from.b) * t)),
            static_cast<unsigned char>(from.a + static_cast<int>((to.a - from.a) * t))
        };
    }

    void AppendOutputLines(std::vector<std::string>& outputLines, const std::string& text)
    {
        if (text.empty())
        {
            return;
        }

        std::istringstream stream(text);
        std::string line;
        while (std::getline(stream, line))
        {
            if (!line.empty() && line.back() == '\r')
            {
                line.pop_back();
            }
            outputLines.push_back(line);
        }
    }

    int GetSpriteIndex(char tile)
    {
        switch (tile)
        {
        case '#': return 0;
        case '.': return 5;
        case '@': return 12;
        case '+': return 12;
        case '$': return 3;
        case '*': return 4;
        case ' ': return 1;
        case 'D': return 2;
        default: return 1;
        }
    }

    void DrawFallbackTile(char tile, const Rectangle& destination)
    {
        DrawRectangleRounded(destination, 0.1f, 8, Color{ 80, 86, 98, 255 });

        switch (tile)
        {
        case '#':
            DrawRectangleRounded(destination, 0.12f, 8, Color{ 92, 118, 148, 255 });
            break;
        case '.':
            DrawCircle(static_cast<int>(destination.x + destination.width * 0.5f), static_cast<int>(destination.y + destination.height * 0.5f), destination.width * 0.12f, Color{ 255, 215, 90, 255 });
            break;
        case '@':
            DrawCircle(static_cast<int>(destination.x + destination.width * 0.5f), static_cast<int>(destination.y + destination.height * 0.5f), destination.width * 0.28f, Color{ 110, 220, 255, 255 });
            break;
        case '+':
            DrawCircle(static_cast<int>(destination.x + destination.width * 0.5f), static_cast<int>(destination.y + destination.height * 0.5f), destination.width * 0.28f, Color{ 110, 220, 255, 255 });
            DrawCircleLines(static_cast<int>(destination.x + destination.width * 0.5f), static_cast<int>(destination.y + destination.height * 0.5f), destination.width * 0.18f, Color{ 255, 215, 90, 255 });
            break;
        case '$':
            DrawRectangleRounded(
                Rectangle{
                    destination.x + destination.width * 0.2f,
                    destination.y + destination.height * 0.2f,
                    destination.width * 0.6f,
                    destination.height * 0.6f
                },
                0.1f,
                8,
                Color{ 181, 120, 65, 255 });
            break;
        case '*':
            DrawRectangleRounded(
                Rectangle{
                    destination.x + destination.width * 0.2f,
                    destination.y + destination.height * 0.2f,
                    destination.width * 0.6f,
                    destination.height * 0.6f
                },
                0.1f,
                8,
                Color{ 181, 120, 65, 255 });
            DrawCircleLines(static_cast<int>(destination.x + destination.width * 0.5f), static_cast<int>(destination.y + destination.height * 0.5f), destination.width * 0.18f, Color{ 255, 215, 90, 255 });
            break;
        default:
            break;
        }
    }
}

namespace renderer
{
    struct RaylibRenderer::Impl
    {
        Texture2D sprites = { 0 };
        bool hasSprites = false;
        bool useFallbackGraphics = false;
        std::string spriteSheetPath;
        unix_system::UnixTerminal* terminal = nullptr;
        unix_system::UnixMission* mission = nullptr;

        std::string inputLine = "";
        std::vector<std::string> outputLines;
        bool terminalActive = false;

        // Sokoban 与 Terminal 联动提示
        bool wasPuzzleComplete = false;
        bool wasMissionComplete = false;
        int feedbackLevel = -1;
        std::string feedbackMessage;
        double feedbackUntil = 0.0;
    };

    RaylibRenderer::RaylibRenderer(
        unix_system::UnixTerminal& terminal,
        unix_system::UnixMission& mission)
        : impl_(std::make_unique<Impl>())
    {
        impl_->terminal = &terminal;
        impl_->mission = &mission;

        SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
        InitWindow(kWindowWidth, kWindowHeight, "UNIX SYSTEM: FILE RESCUE");
        SetExitKey(KEY_NULL);

        const std::string iconPath = FindWindowIconPath();
        if (!iconPath.empty())
        {
            Image icon = LoadImage(iconPath.c_str());
            if (icon.data != nullptr)
            {
                SetWindowIcon(icon);
                UnloadImage(icon);
            }
        }

        SetTargetFPS(60);

        impl_->spriteSheetPath = FindSpriteSheetPath();
        if (fs::exists(impl_->spriteSheetPath))
        {
            impl_->sprites = LoadTexture(impl_->spriteSheetPath.c_str());
            impl_->hasSprites = impl_->sprites.id != 0;
        }
    }

    RaylibRenderer::~RaylibRenderer()
    {
        if (impl_->hasSprites)
        {
            UnloadTexture(impl_->sprites);
        }

        if (IsWindowReady())
        {
            CloseWindow();
        }
    }

    bool RaylibRenderer::IsOpen() const
    {
        return IsWindowReady() && !WindowShouldClose();
    }

    bool RaylibRenderer::IsTerminalActive() const
    {
        return impl_->terminalActive;
    }

    void RaylibRenderer::ToggleGraphicsMode()
    {
        impl_->useFallbackGraphics = !impl_->useFallbackGraphics;
    }

    RaylibRenderer::RenderLayout RaylibRenderer::CalculateLayout(const game::GameLogic& gameState) const
    {
        RenderLayout layout;
        layout.fieldWidth = std::max(1, gameState.GetWidth());
        layout.fieldHeight = std::max(1, gameState.GetHeight());
        layout.displayWidth = std::max(8, layout.fieldWidth);
        layout.displayHeight = std::max(8, layout.fieldHeight);

        const float hudScale = GetHudScale();
        const float horizontalPadding = std::max(16.0f, kHorizontalPadding * hudScale);
        const float topPadding = std::max(64.0f, kTopPadding * hudScale);
        const float bottomPadding = std::max(64.0f, kBottomPadding * hudScale);
        const float usableWidth = static_cast<float>(GetScreenWidth()) - (horizontalPadding * 2.0f);
        const float usableHeight = static_cast<float>(GetScreenHeight()) - topPadding - bottomPadding;
        layout.tileSize = std::max(12.0f, std::floor(std::min(
            usableWidth / static_cast<float>(layout.displayWidth),
            usableHeight / static_cast<float>(layout.displayHeight))));

        layout.boardWidth = layout.tileSize * static_cast<float>(layout.displayWidth);
        layout.boardHeight = layout.tileSize * static_cast<float>(layout.displayHeight);
        layout.startX = std::round(std::max(horizontalPadding, (static_cast<float>(GetScreenWidth()) - layout.boardWidth) * 0.5f));
        layout.startY = topPadding;
        layout.fieldStartX = std::round(layout.startX + (static_cast<float>(layout.displayWidth - layout.fieldWidth) * layout.tileSize * 0.5f));
        layout.fieldStartY = std::round(layout.startY + (static_cast<float>(layout.displayHeight - layout.fieldHeight) * layout.tileSize * 0.5f));
        return layout;
    }

    void RaylibRenderer::DrawTile(char tile, const Rectangle& destination, Color tint) const
    {
        DrawRectangleRec(destination, tile == ' ' ? Color{ 30, 34, 42, 255 } : Color{ 62, 67, 77, 255 });

        const int spriteIndex = GetSpriteIndex(tile);
        const bool useSpriteGraphics = impl_->hasSprites && !impl_->useFallbackGraphics;
        constexpr float spriteWidth = 225.0f;
        constexpr float spriteHeight = 225.0f;
        if (useSpriteGraphics && spriteIndex >= 0)
        {
            const int spriteColumn = spriteIndex % kSpriteColumns;
            const int spriteRow = spriteIndex / kSpriteColumns;
            const int hPadding = 25 * spriteColumn + 25;
            const int vPadding = 75 * spriteRow + 25;
            DrawTexturePro(
                impl_->sprites,
                Rectangle{
                    spriteWidth * static_cast<float>(spriteColumn) + hPadding,
                    spriteHeight * static_cast<float>(spriteRow) + vPadding,
                    spriteWidth,
                    spriteHeight
                },
                destination,
                Vector2{ 0.0f, 0.0f },
                0.0f,
                tint);
        }
        else if (spriteIndex >= 0)
        {
            DrawFallbackTile(tile, destination);
        }
    }

    void RaylibRenderer::DrawBoard(const game::GameLogic& gameState, const RenderLayout& layout, std::vector<AnimatedCrate>& animatedCrates) const
    {
        const game::CutsceneState& cutsceneState = gameState.GetCutsceneState();
        const bool showFinalCutscene = cutsceneState.isActive;
        const game::Position playerPosition = gameState.GetPlayerPosition();

        DrawRectangleRounded(
            Rectangle{ layout.startX - 8.0f, layout.startY - 8.0f, layout.boardWidth + 16.0f, layout.boardHeight + 16.0f },
            0.02f,
            8,
            Color{ 36, 41, 50, 255 });

        for (int y = 0; y < gameState.GetHeight(); ++y)
        {
            for (int x = 0; x < gameState.GetWidth(); ++x)
            {
                char tile = gameState.GetRenderTile(x, y);
                const Rectangle destination =
                {
                    layout.fieldStartX + static_cast<float>(x) * layout.tileSize,
                    layout.fieldStartY + static_cast<float>(y) * layout.tileSize,
                    layout.tileSize,
                    layout.tileSize
                };

                if (showFinalCutscene)
                {
                    if (x == playerPosition.x && y == playerPosition.y)
                    {
                        tile = tile == '+' ? '.' : ' ';
                    }
                    else if (tile == '$' || tile == '*')
                    {
                        animatedCrates.push_back({ tile, destination });
                        tile = tile == '*' ? '.' : ' ';
                    }
                }

                DrawTile(tile, destination, WHITE);
            }
        }
    }

    void RaylibRenderer::DrawHud(const game::GameLogic& gameState) const
    {
        const float hudScale = GetHudScale();
        const int margin = ScaleHudSize(24, hudScale, 12);
        const int titleSize = ScaleHudSize(36, hudScale, 20);
        const int textSize = ScaleHudSize(24, hudScale, 20);
        const int controlsSize = ScaleHudSize(20, hudScale, 20);
        const int statusSize = ScaleHudSize(20, hudScale, 20);

        const int controlsY = GetScreenHeight() - margin - controlsSize;
        const int statsY = controlsY - textSize - ScaleHudSize(8, hudScale, 4);
        const int statusY = statsY - statusSize - ScaleHudSize(8, hudScale, 4);

        const bool compactHud = hudScale < 1.0f;

        // Game title
        DrawText("UNIX SYSTEM: FILE RESCUE",
            margin, margin, titleSize, RAYWHITE);

        // Level information
        DrawText(
            TextFormat("Level %d / %d: %s",
                gameState.GetLevelNumber(),
                gameState.GetLevelCount(),
                gameState.GetLevelName().c_str()),
            margin,
            margin + titleSize + ScaleHudSize(4, hudScale, 2),
            textSize,
            LIGHTGRAY);

        // Mission progress
        if (impl_->mission != nullptr)
        {
            const auto& missions = impl_->mission->GetMissions();

            const int missionY = margin + titleSize + textSize
                + ScaleHudSize(24, hudScale, 16);

            DrawText("MISSION OBJECTIVES",
                margin, missionY, textSize, GOLD);

            DrawText(
                TextFormat("Progress: %d / %d",
                    impl_->mission->GetCompletedCount(),
                    impl_->mission->GetMissionCount()),
                margin,
                missionY + textSize + ScaleHudSize(6, hudScale, 4),
                textSize,
                RAYWHITE);

            for (int i = 0; i < static_cast<int>(missions.size()); i++)
            {
                const Color missionColor = missions[i].completed
                    ? Color{ 120, 230, 140, 255 }
                : LIGHTGRAY;

                const char* mark = missions[i].completed ? "[DONE]" : "[ ]";

                DrawText(
                    TextFormat("%s %s", mark, missions[i].title.c_str()),
                    margin,
                    missionY + textSize * 2
                    + ScaleHudSize(12 + i * 30, hudScale, 8 + i * 24),
                    ScaleHudSize(20, hudScale, 16),
                    missionColor);
            }
        }

        // Game statistics
        DrawText(TextFormat("Moves: %d",
            gameState.GetMoveCount()),
            margin, statsY, textSize, RAYWHITE);

        DrawText(TextFormat("Level Score: %d",
            gameState.GetLevelScore()),
            margin + ScaleHudSize(196, hudScale, 196),
            statsY, textSize, RAYWHITE);

        DrawText(TextFormat("Total Score: %d",
            gameState.GetTotalScore()),
            margin + ScaleHudSize(416, hudScale, 416),
            statsY, textSize, RAYWHITE);

        // Controls
        DrawText(
            compactHud
            ? "Arrows move, T terminal, N/P level, R reset, G graphics, Q/Esc quit"
            : "Controls: WASD/Arrows move, T terminal, N/P level, R reset, G toggle graphics, Q/Esc quit",
            margin, controlsY, controlsSize, LIGHTGRAY);

        // Status
        const game::CutsceneState& cutsceneState =
            gameState.GetCutsceneState();

        if (!impl_->hasSprites)
        {
            DrawText(
                TextFormat("Sprite sheet not found: %s",
                    impl_->spriteSheetPath.c_str()),
                margin, statusY,
                ScaleHudSize(18, hudScale, 11),
                ORANGE);
        }
        else if (impl_->useFallbackGraphics)
        {
            DrawText("Fallback graphics enabled.",
                margin, statusY, statusSize, ORANGE);
        }
        else if (gameState.IsComplete() && !cutsceneState.isOverlayVisible)
        {
            DrawText("Device connected! Press T for Terminal or N/P/R/Q.",
                margin, statusY, statusSize,
                Color{ 120, 230, 140, 255 });
        }
    }

    void RaylibRenderer::DrawCompletionScore(const game::GameLogic& gameState) const
    {
        if (!gameState.ShouldShowCompletionScore())
        {
            return;
        }

        const char* title = gameState.GetLevelNumber() == gameState.GetLevelCount() ? "Final Stage Clear!" : "Stage Clear!";
        const char* stageScoreText = TextFormat("Stage Score: %d", gameState.GetCompletedLevelScore());
        const char* totalScoreText = TextFormat("Total Score: %d", gameState.GetTotalScore());
        const int panelWidth = 420;
        const int panelHeight = 130;
        const int panelX = (GetScreenWidth() - panelWidth) / 2;
        const int panelY = 28;

        DrawRectangleRounded(
            Rectangle{ static_cast<float>(panelX), static_cast<float>(panelY), static_cast<float>(panelWidth), static_cast<float>(panelHeight) },
            0.12f,
            10,
            Fade(BLACK, 0.8f));
        DrawText(title, panelX + 30, panelY + 18, 30, Color{ 255, 230, 120, 255 });
        DrawText(stageScoreText, panelX + 30, panelY + 62, 28, RAYWHITE);
        DrawText(totalScoreText, panelX + 30, panelY + 94, 24, Color{ 120, 230, 140, 255 });
    }

    void RaylibRenderer::DrawStatusOverlay(const game::GameLogic& gameState) const
    {
        const std::string& statusMessage = gameState.GetStatusMessage();
        if (statusMessage.empty())
        {
            return;
        }

        const int panelWidth = 420;
        const int panelHeight = 110;
        const int panelX = (GetScreenWidth() - panelWidth) / 2;
        const int panelY = (GetScreenHeight() - panelHeight) / 2;

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.35f));
        DrawRectangleRounded(
            Rectangle{ static_cast<float>(panelX), static_cast<float>(panelY), static_cast<float>(panelWidth), static_cast<float>(panelHeight) },
            0.12f,
            10,
            Fade(BLACK, 0.86f));
        DrawText("Please wait", panelX + 30, panelY + 20, 30, Color{ 255, 230, 120, 255 });
        DrawText(statusMessage.c_str(), panelX + 30, panelY + 62, 24, RAYWHITE);
    }

    void RaylibRenderer::DrawFireworks(float progress) const
    {
        struct Firework
        {
            Vector2 center;
            float startProgress;
            float radius;
            Color color;
        };

        static constexpr Firework fireworks[] =
        {
            { { 190.0f, 170.0f }, 0.12f, 58.0f, Color{ 255, 208, 96, 255 } },
            { { 1040.0f, 155.0f }, 0.18f, 62.0f, Color{ 255, 120, 120, 255 } },
            { { 320.0f, 250.0f }, 0.24f, 66.0f, Color{ 120, 220, 255, 255 } },
            { { 880.0f, 240.0f }, 0.30f, 70.0f, Color{ 180, 255, 150, 255 } },
            { { 640.0f, 120.0f }, 0.36f, 76.0f, Color{ 255, 170, 255, 255 } },
            { { 230.0f, 110.0f }, 0.44f, 84.0f, Color{ 255, 235, 140, 255 } },
            { { 1060.0f, 120.0f }, 0.50f, 88.0f, Color{ 255, 160, 210, 255 } },
            { { 440.0f, 180.0f }, 0.56f, 94.0f, Color{ 140, 255, 215, 255 } },
            { { 830.0f, 170.0f }, 0.62f, 98.0f, Color{ 255, 190, 120, 255 } },
            { { 630.0f, 260.0f }, 0.68f, 108.0f, Color{ 180, 200, 255, 255 } },
            { { 300.0f, 320.0f }, 0.74f, 118.0f, Color{ 255, 140, 140, 255 } },
            { { 980.0f, 310.0f }, 0.78f, 124.0f, Color{ 255, 230, 120, 255 } }
        };

        constexpr float kBurstDuration = 0.16f;
        for (const Firework& firework : fireworks)
        {
            const float localProgress = Clamp01((progress - firework.startProgress) / kBurstDuration);
            if (localProgress <= 0.0f || localProgress >= 1.0f)
            {
                continue;
            }

            const float intensity = 0.55f + EaseOutCubic(progress) * 0.75f;
            const float burstAlpha = (1.0f - localProgress) * std::min(1.0f, intensity);
            const float burstRadius = firework.radius * EaseOutCubic(localProgress);
            const int sparkCount = 12 + static_cast<int>(std::floor(EaseOutCubic(progress) * 16.0f));
            for (int sparkIndex = 0; sparkIndex < sparkCount; ++sparkIndex)
            {
                const float angle = (static_cast<float>(sparkIndex) / static_cast<float>(sparkCount)) * 6.28318530718f;
                const Vector2 direction = { std::cos(angle), std::sin(angle) };
                const float sparkLength = 0.02f + localProgress * 0.35f;
                const Vector2 inner =
                {
                    firework.center.x + direction.x * burstRadius * 0.28f + sparkLength * direction.x * burstRadius,
                    firework.center.y + direction.y * burstRadius * 0.28f + sparkLength * direction.y * burstRadius
                };
                const Vector2 outer =
                {
                    firework.center.x + direction.x * burstRadius,
                    firework.center.y + direction.y * burstRadius
                };
                DrawLineEx(inner, outer, 2.5f + (1.0f - localProgress) * intensity * 1.6f, Fade(firework.color, burstAlpha));

                const float emberRadius = burstRadius * (1.22f + localProgress * 0.98f);
                const float gravity = 0.28f + localProgress * localProgress * localProgress * 98.5f;
                const Vector2 ember =
                {
                    firework.center.x + direction.x * emberRadius,
                    firework.center.y + direction.y * emberRadius + gravity
                };
                const Color emberColor = LerpColor(WHITE, firework.color, localProgress);
                DrawCircleV(ember, 1.5f + intensity * 1.8f, Fade(emberColor, burstAlpha * 0.8f));
            }

            DrawCircleV(firework.center, 5.0f + (1.0f - localProgress) * (6.0f + intensity * 3.0f), Fade(WHITE, burstAlpha * 0.9f));
        }
    }

    void RaylibRenderer::DrawFinalCutscene(const game::GameLogic& gameState, const RenderLayout& layout, const std::vector<AnimatedCrate>& animatedCrates) const
    {
        const game::CutsceneState& cutsceneState = gameState.GetCutsceneState();
        if (!cutsceneState.isActive)
        {
            return;
        }

        const float progress = Clamp01(cutsceneState.progress);
        const float warmth = 0.18f + EaseOutCubic(progress) * 0.24f;
        const game::Position playerPosition = gameState.GetPlayerPosition();
        const float bounceWindow = Clamp01((progress - 0.08f) / 0.5f);
        const float bounceOffset = -std::fabs(std::sin(progress * 22.0f)) * layout.tileSize * 0.28f * bounceWindow;
        const char playerTile = gameState.GetRenderTile(playerPosition.x, playerPosition.y);
        const Rectangle playerDestination =
        {
            layout.fieldStartX + static_cast<float>(playerPosition.x) * layout.tileSize,
            layout.fieldStartY + static_cast<float>(playerPosition.y) * layout.tileSize,
            layout.tileSize,
            layout.tileSize
        };
        DrawTile(
            playerTile,
            Rectangle{
                playerDestination.x,
                playerDestination.y + bounceOffset,
                playerDestination.width,
                playerDestination.height
            },
            WHITE);

        const float helperArrival = EaseOutCubic(Clamp01((progress - 0.28f) / 0.22f));
        const float pushProgress = EaseInOutSine(Clamp01((progress - 0.48f) / 0.22f));
        const float stackCenterX = static_cast<float>(GetScreenWidth()) * 0.5f;
        const float offscreenMargin = layout.tileSize * 2.0f;

        for (std::size_t crateIndex = 0; crateIndex < animatedCrates.size(); ++crateIndex)
        {
            const AnimatedCrate& animatedCrate = animatedCrates[crateIndex];
            const float direction = (animatedCrate.destination.x + animatedCrate.destination.width * 0.5f) < stackCenterX ? -1.0f : 1.0f;
            const float offscreenTargetX = direction < 0.0f
                ? -animatedCrate.destination.width - offscreenMargin
                : static_cast<float>(GetScreenWidth()) + offscreenMargin;
            const float crateX = animatedCrate.destination.x + (offscreenTargetX - animatedCrate.destination.x) * pushProgress;
            const Rectangle movedCrateDestination =
            {
                crateX,
                animatedCrate.destination.y,
                animatedCrate.destination.width,
                animatedCrate.destination.height
            };
            if (movedCrateDestination.x + movedCrateDestination.width > 0.0f && movedCrateDestination.x < static_cast<float>(GetScreenWidth()))
            {
                DrawTile(animatedCrate.tile, movedCrateDestination, WHITE);
            }

            const float helperTargetX = movedCrateDestination.x - direction * layout.tileSize * 0.92f;
            const float helperStartX = direction < 0.0f
                ? static_cast<float>(GetScreenWidth()) + offscreenMargin
                : -offscreenMargin;
            const float helperX = helperStartX + (helperTargetX - helperStartX) * helperArrival;
            const float helperBob = std::fabs(std::sin(progress * 18.0f + static_cast<float>(crateIndex) * 0.65f)) * layout.tileSize * 0.07f;
            DrawTile(
                '@',
                Rectangle{
                    helperX,
                    movedCrateDestination.y - helperBob,
                    layout.tileSize,
                    layout.tileSize
                },
                WHITE);
        }

        DrawFireworks(progress);
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(Color{ 255, 152, 70, 255 }, warmth));
    }

    void RaylibRenderer::DrawFinalScoreOverlay(const game::GameLogic& gameState) const
    {
        const game::CutsceneState& cutsceneState = gameState.GetCutsceneState();
        if (!cutsceneState.isOverlayVisible)
        {
            return;
        }

        const float alpha = Clamp01(cutsceneState.overlayOpacity);
        const int totalScore = gameState.GetTotalScore();

        const char* rating = "B";
        Color ratingColor = Color{ 180, 210, 255, 255 };

        if (totalScore >= 8000)
        {
            rating = "S";
            ratingColor = Color{ 255, 215, 80, 255 };
        }
        else if (totalScore >= 5000)
        {
            rating = "A";
            ratingColor = Color{ 120, 235, 160, 255 };
        }

        DrawRectangle(
            0,
            0,
            GetScreenWidth(),
            GetScreenHeight(),
            Fade(BLACK, 0.35f + alpha * 0.5f));

        const int panelWidth = 460;
        const int panelHeight = 270;
        const int panelX = (GetScreenWidth() - panelWidth) / 2;
        const int panelY = (GetScreenHeight() - panelHeight) / 2;

        DrawRectangleRounded(
            Rectangle{
                static_cast<float>(panelX),
                static_cast<float>(panelY),
                static_cast<float>(panelWidth),
                static_cast<float>(panelHeight)
            },
            0.12f,
            10,
            Fade(Color{ 32, 18, 14, 255 }, 0.82f * alpha));

        DrawText(
            "Final Score",
            panelX + 112,
            panelY + 25,
            38,
            Fade(Color{ 255, 226, 155, 255 }, alpha));

        DrawText(
            TextFormat("Total Score: %d", totalScore),
            panelX + 86,
            panelY + 80,
            30,
            Fade(RAYWHITE, alpha));

        DrawText(
            TextFormat("Rating: %s", rating),
            panelX + 145,
            panelY + 125,
            38,
            Fade(ratingColor, alpha));

        DrawText(
            "Thanks for playing!",
            panelX + 98,
            panelY + 180,
            24,
            Fade(Color{ 255, 202, 170, 255 }, alpha));

        DrawText(
            "Press Q or Esc to exit",
            panelX + 110,
            panelY + 220,
            22,
            Fade(LIGHTGRAY, alpha));
    }

    void RaylibRenderer::Render(const game::GameLogic& gameState) const
    {
        const int currentLevel = gameState.GetLevelNumber();
        if (impl_->feedbackLevel != currentLevel)
        {
            impl_->feedbackLevel = currentLevel;
            impl_->terminalActive = false;
            impl_->inputLine.clear();
            impl_->outputLines.clear();
            impl_->feedbackMessage.clear();
            impl_->feedbackUntil = 0.0;

            impl_->wasPuzzleComplete = gameState.IsComplete();
            impl_->wasMissionComplete =
                (impl_->mission != nullptr) &&
                (impl_->mission->GetMissionCount() > 0) &&
                impl_->mission->IsMissionComplete();
        }

        const bool puzzleComplete = gameState.IsComplete();
        const bool hasValidMissions = (impl_->mission != nullptr) && (impl_->mission->GetMissionCount() > 0);
        const bool missionComplete = hasValidMissions && impl_->mission->IsMissionComplete();

        if (puzzleComplete && !impl_->wasPuzzleComplete)
        {
            impl_->feedbackMessage = "DEVICE CONNECTED!";
            impl_->feedbackUntil = GetTime() + 2.5;
        }

        if (missionComplete && !impl_->wasMissionComplete)
        {
            impl_->feedbackMessage = "SYSTEM REPAIRED!";
            impl_->feedbackUntil = GetTime() + 2.5;
        }

        impl_->wasPuzzleComplete = puzzleComplete;
        impl_->wasMissionComplete = missionComplete;

        const game::CutsceneState& cutsceneState = gameState.GetCutsceneState();
        const bool isCutscenePlaying = cutsceneState.isActive || cutsceneState.isOverlayVisible;

        if (!impl_->terminalActive && !isCutscenePlaying)
        {
            if (IsKeyPressed(KEY_G))
            {
                impl_->useFallbackGraphics = !impl_->useFallbackGraphics;
            }
            else if (IsKeyPressed(KEY_T))
            {
                if (gameState.IsComplete())
                {
                    impl_->terminalActive = true;
                }
                else
                {
                    impl_->feedbackMessage = "CONNECT THE DEVICE FIRST!";
                    impl_->feedbackUntil = GetTime() + 2.5;
                }
            }
        }
        else if (impl_->terminalActive)
        {
            if (IsKeyPressed(KEY_ESCAPE))
            {
                impl_->terminalActive = false;
            }
            else
            {
                HandleTerminalInput();
            }
        }

        BeginDrawing();
        ClearBackground(Color{ 24, 28, 36, 255 });

        const RenderLayout layout = CalculateLayout(gameState);
        const bool shouldShowCompletionScore = gameState.ShouldShowCompletionScore();
        const bool shouldShowCutscene = cutsceneState.isActive;
        const bool shouldShowFinalScoreOverlay = cutsceneState.isOverlayVisible;
        std::vector<AnimatedCrate> animatedCrates;

        DrawBoard(gameState, layout, animatedCrates);
        DrawHud(gameState);

        if (GetTime() < impl_->feedbackUntil &&
            !impl_->feedbackMessage.empty())
        {
            const int boxWidth = 520;
            const int boxHeight = 64;
            const int boxX = (GetScreenWidth() - boxWidth) / 2;
            const int boxY = 105;

            DrawRectangleRounded(
                Rectangle{
                    static_cast<float>(boxX),
                    static_cast<float>(boxY),
                    static_cast<float>(boxWidth),
                    static_cast<float>(boxHeight)
                },
                0.2f,
                8,
                Fade(Color{ 18, 28, 38, 255 }, 0.92f));

            const int messageWidth =
                MeasureText(impl_->feedbackMessage.c_str(), 28);
            DrawText(
                impl_->feedbackMessage.c_str(),
                (GetScreenWidth() - messageWidth) / 2,
                boxY + 18,
                28,
                Color{ 130, 245, 165, 255 });
        }

        if (shouldShowCompletionScore)
        {
            DrawCompletionScore(gameState);
        }

        if (shouldShowCutscene)
        {
            DrawFinalCutscene(gameState, layout, animatedCrates);

            if (shouldShowFinalScoreOverlay)
            {
                DrawFinalScoreOverlay(gameState);
            }
        }
        else if (shouldShowFinalScoreOverlay)
        {
            DrawFinalScoreOverlay(gameState);
        }

        DrawStatusOverlay(gameState);

        DrawTerminal();

        if (!impl_->terminalActive)
        {
            input::RaylibInputHandler::CachePendingInput();
        }

        EndDrawing();
    }

    void RaylibRenderer::HandleTerminalInput() const
    {
        if (!impl_->terminalActive || impl_->terminal == nullptr)
        {
            return;
        }

        int key = GetCharPressed();
        while (key > 0)
        {
            if (key >= 32 && key <= 125)
            {
                impl_->inputLine.push_back(static_cast<char>(key));
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !impl_->inputLine.empty())
        {
            impl_->inputLine.pop_back();
        }

        if (IsKeyPressed(KEY_ENTER))
        {
            const std::string command = impl_->inputLine;
            impl_->inputLine.clear();
            impl_->outputLines.push_back("$ " + command);

            if (command == "exit" || command == "quit")
            {
                impl_->terminalActive = false;
                return;
            }

            if (command == "clear")
            {
                impl_->outputLines.clear();
                return;
            }

            const std::string result = impl_->terminal->ExecuteCommand(command);
            AppendOutputLines(impl_->outputLines, result);
        }
    }

    void RaylibRenderer::DrawTerminal() const
    {
        if (!impl_->terminalActive)
        {
            return;
        }

        const int panelWidth = std::min(920, GetScreenWidth() - 64);
        const int panelHeight = std::min(600, GetScreenHeight() - 100);
        const int panelX = (GetScreenWidth() - panelWidth) / 2;
        const int panelY = (GetScreenHeight() - panelHeight) / 2;

        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.50f));

        DrawRectangleRounded(
            Rectangle{
                static_cast<float>(panelX),
                static_cast<float>(panelY),
                static_cast<float>(panelWidth),
                static_cast<float>(panelHeight)
            },
            0.03f,
            8,
            Fade(Color{ 14, 20, 26, 255 }, 0.96f));

        DrawRectangleRoundedLines(
            Rectangle{
                static_cast<float>(panelX),
                static_cast<float>(panelY),
                static_cast<float>(panelWidth),
                static_cast<float>(panelHeight)
            },
            0.03f,
            8,
            Color{ 90, 210, 145, 255 });

        DrawText("UNIX TERMINAL - SYSTEM RECOVERY CONSOLE (Esc to close)", panelX + 20, panelY + 14, 20, Color{ 90, 210, 145, 255 });

        int currentY = panelY + 46;

        if (impl_->mission != nullptr)
        {
            const auto& missions = impl_->mission->GetMissions();

            int contentHeight = 32;
            for (const auto& m : missions)
            {
                contentHeight += m.description.empty() ? 24 : 44;
            }

            DrawRectangleRounded(
                Rectangle{
                    static_cast<float>(panelX + 16),
                    static_cast<float>(currentY),
                    static_cast<float>(panelWidth - 32),
                    static_cast<float>(contentHeight)
                },
                0.06f,
                6,
                Color{ 22, 32, 42, 255 });

            DrawText("REQUIRED OPERATIONS (Complete all tasks below):", panelX + 28, currentY + 8, 18, GOLD);
            currentY += 30;

            for (size_t i = 0; i < missions.size(); ++i)
            {
                const bool done = missions[i].completed;
                const Color titleColor = done ? Color{ 120, 235, 150, 255 } : Color{ 255, 230, 140, 255 };
                const Color descColor = done ? Color{ 100, 180, 130, 255 } : Color{ 195, 215, 230, 255 };
                const char* statusTag = done ? "[DONE]" : "[TODO]";

                DrawText(
                    TextFormat("%s %d. %s", statusTag, static_cast<int>(i + 1), missions[i].title.c_str()),
                    panelX + 28,
                    currentY,
                    18,
                    titleColor);
                currentY += 22;

                if (!missions[i].description.empty())
                {
                    DrawText(
                        TextFormat("    -> %s", missions[i].description.c_str()),
                        panelX + 36,
                        currentY,
                        16,
                        descColor);
                    currentY += 22;
                }
            }

            currentY += 12;
        }

        const int inputAreaHeight = 46;
        const int outputAreaHeight = (panelY + panelHeight - inputAreaHeight) - currentY;
        const int lineHeight = 22;
        const int maxVisibleLines = std::max(1, outputAreaHeight / lineHeight);
        const int totalLines = static_cast<int>(impl_->outputLines.size());
        const int startLine = std::max(0, totalLines - maxVisibleLines);

        for (int i = startLine; i < totalLines; ++i)
        {
            DrawText(impl_->outputLines[i].c_str(), panelX + 20, currentY, 18, RAYWHITE);
            currentY += lineHeight;
        }

        const int inputY = panelY + panelHeight - 36;
        DrawLine(panelX + 16, inputY - 8, panelX + panelWidth - 16, inputY - 8, Color{ 55, 70, 85, 255 });

        const std::string promptLine = "$ " + impl_->inputLine + "_";
        DrawText(promptLine.c_str(), panelX + 20, inputY, 20, Color{ 130, 245, 165, 255 });
    }
}

#endif