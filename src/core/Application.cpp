#include "Application.h"

#include "../audio/AudioPlayer.h"
#include "../assets/AssetManager.h"
#include "../game/GameLogic.h"
#ifdef LOAD_AND_LOCK_USE_RAYLIB
#include "../input/RaylibInputHandler.h"
#include "../renderer/RaylibRenderer.h"
#else
#include "../input/InputHandler.h"
#include "../renderer/ConsoleRenderer.h"
#endif

#include <iostream>
#include <chrono>
#include <string>
#include <thread>
#include <vector>

namespace core
{
    // 初始化 UNIX 文件系统和终端
    Application::Application()
        : unixFileSystem_(),
        unixMission_(),
        unixTerminal_(unixFileSystem_, unixMission_)
    {
    }

    int Application::Run()
    {
        using Clock = std::chrono::steady_clock;

        constexpr auto kCompletionScoreDisplayDuration = std::chrono::milliseconds(1500);

        audio::AudioPlayer audioPlayer;
        assets::AssetManager assetManager;
        std::vector<assets::LevelData> levels;
        std::string error;
        if (!assetManager.LoadLevels(levels, error))
        {
            std::cerr << "Failed to load levels: " << error << '\n';
            return 1;
        }

        // UNIX SYSTEM: FILE RESCUE 只使用前 5 个关卡
        if (levels.size() > 5)
        {
            levels.resize(5);
        }

        game::GameLogic gameState;
        std::size_t currentLevelIndex = 0;
        std::vector<int> bestLevelScores(levels.size(), 0);
        int totalScore = 0;
        int lastCompletedLevelScore = 0;
        bool hasProcessedCompletionForCurrentLevel = false;
        bool showCompletionScore = false;
        bool shouldAdvanceToNextLevel = false;
        Clock::time_point completionScoreDisplayUntil = Clock::time_point::min();
        bool wasLevelComplete = false;
        game::CutscenePlayer cutscenePlayer;

        const auto calculateLevelScore = [&](int moveCount)
        {
            return std::max(100, 2500 - (moveCount * 25));
        };



        // 加载当前关卡
        const auto loadCurrentLevel = [&]() -> bool
            {
                error.clear();

                if (!gameState.Load(levels[currentLevelIndex].rows, error))
                {
                    return false;
                }

                // 初始化当前关卡的 UNIX 文件系统
                unixFileSystem_.ResetForLevel(
                    static_cast<int>(currentLevelIndex + 1));

                // 加载当前关卡的 UNIX 任务
                unixMission_.LoadMission(
                    static_cast<int>(currentLevelIndex + 1));

                gameState.SetLevelContext(
                    levels[currentLevelIndex].name,
                    static_cast<int>(currentLevelIndex + 1),
                    static_cast<int>(levels.size()));

                return true;
            };

        // 检查当前关卡是否完成
        const auto isCurrentLevelComplete = [&]() -> bool
            {
                return gameState.IsComplete() &&
                    unixMission_.IsMissionComplete();
            };

        // 重置通关状态
        const auto resetCompletionState = [&]()
            {
                hasProcessedCompletionForCurrentLevel = false;
                showCompletionScore = false;
                shouldAdvanceToNextLevel = false;
                lastCompletedLevelScore = 0;
                completionScoreDisplayUntil = Clock::time_point::min();

                wasLevelComplete = isCurrentLevelComplete();

                cutscenePlayer.Reset();
            };

        // 更新分数显示
        const auto updateScoreContext = [&]()
            {
                gameState.SetScoreContext(
                    bestLevelScores[currentLevelIndex],
                    totalScore,
                    showCompletionScore,
                    lastCompletedLevelScore);

                gameState.SetCutsceneState(cutscenePlayer.GetState());
            };


        if (!loadCurrentLevel())
        {
            std::cerr << "Failed to initialize level: " << error << '\n';
            return 1;
        }

        updateScoreContext();

#ifdef LOAD_AND_LOCK_USE_RAYLIB
        input::RaylibInputHandler inputHandler;
        renderer::RaylibRenderer renderer(
            unixTerminal_,
            unixMission_);
        gameState.SetStatusMessage("Initializing audio...");
        renderer.Render(gameState);
        audioPlayer.Initialize();
        gameState.SetStatusMessage("");
#else
        input::InputHandler inputHandler;
        renderer::ConsoleRenderer renderer;
        audioPlayer.Initialize();
#endif

        while (renderer.IsOpen())
        {
            cutscenePlayer.Update(Clock::now());

            updateScoreContext();
#ifdef LOAD_AND_LOCK_USE_RAYLIB
            const bool terminalWasActive = renderer.IsTerminalActive();
#endif
            renderer.Render(gameState);

            if (!hasProcessedCompletionForCurrentLevel &&
                isCurrentLevelComplete())
            {
                const int levelScore = calculateLevelScore(gameState.GetMoveCount());
                if (levelScore > bestLevelScores[currentLevelIndex])
                {
                    totalScore += levelScore - bestLevelScores[currentLevelIndex];
                    bestLevelScores[currentLevelIndex] = levelScore;
                }

                lastCompletedLevelScore = levelScore;
                audioPlayer.PlayLevelComplete();
                showCompletionScore = true;
                shouldAdvanceToNextLevel = currentLevelIndex + 1 < levels.size();
                hasProcessedCompletionForCurrentLevel = true;
                completionScoreDisplayUntil = Clock::now() + kCompletionScoreDisplayDuration;
            }

            if (showCompletionScore)
            {
                if (Clock::now() < completionScoreDisplayUntil || audioPlayer.IsLevelCompletePlaying())
                {
                    std::this_thread::sleep_for(std::chrono::milliseconds(16));
                    continue;
                }

                showCompletionScore = false;
                if (shouldAdvanceToNextLevel)
                {
                    ++currentLevelIndex;
                    if (!loadCurrentLevel())
                    {
                        std::cerr << "Failed to initialize level: " << error << '\n';
                        return 1;
                    }

                    resetCompletionState();
                }
                else
                {
                    cutscenePlayer.Start(Clock::now());
                    audioPlayer.PlayBell();
                }
            }
#ifdef LOAD_AND_LOCK_USE_RAYLIB
            // Terminal 打开时，不处理游戏键盘指令
            if (terminalWasActive || renderer.IsTerminalActive())
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(16));
                continue;
            }
#endif

            const game::CutsceneState& cutsceneState = cutscenePlayer.GetState();

            if (cutsceneState.isActive || cutsceneState.isOverlayVisible)
            {
                const input::Command command = inputHandler.ReadCommand();

                if (command == input::Command::Quit)
                {
                    return 0;
                }

                std::this_thread::sleep_for(std::chrono::milliseconds(16));
                continue;
            }


            const auto moveWithFeedback = [&](int dx, int dy)
                {
                    if (gameState.Move(dx, dy))
                    {
                        audioPlayer.PlayMove();

                        // 更新当前关卡的综合完成状态
                        wasLevelComplete = isCurrentLevelComplete();
                    }
                };


            const input::Command command = inputHandler.ReadCommand();
            switch (command)
            {
            case input::Command::MoveUp:
                if (!gameState.IsComplete())
                {
                    moveWithFeedback(0, -1);
                }
                break;
            case input::Command::MoveDown:
                if (!gameState.IsComplete())
                {
                    moveWithFeedback(0, 1);
                }
                break;
            case input::Command::MoveLeft:
                if (!gameState.IsComplete())
                {
                    moveWithFeedback(-1, 0);
                }
                break;
            case input::Command::MoveRight:
                if (!gameState.IsComplete())
                {
                    moveWithFeedback(1, 0);
                }
                break;
            case input::Command::PreviousLevel:
                if (currentLevelIndex > 0)
                {
                    --currentLevelIndex;
                    if (!loadCurrentLevel())
                    {
                        std::cerr << "Failed to initialize level: " << error << '\n';
                        return 1;
                    }

                    resetCompletionState();
                    audioPlayer.PlayPreviousLevel();
                }
                break;
            case input::Command::NextLevel:
                if (currentLevelIndex + 1 < levels.size())
                {
                    ++currentLevelIndex;
                    if (!loadCurrentLevel())
                    {
                        std::cerr << "Failed to initialize level: " << error << '\n';
                        return 1;
                    }

                    resetCompletionState();
                    audioPlayer.PlayNextLevel();
                }
                break;
            case input::Command::Reset:
                gameState.Reset();
                resetCompletionState();
                break;
            case input::Command::Quit:
                return 0;
            case input::Command::None:
            default:
                break;
            }
        }
        return 0;
    }
}
