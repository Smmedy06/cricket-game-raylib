#include "raylib.h"
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
#include <queue>
#include <cstdlib>
#include <ctime>
#include <map>
#include <memory>
#include "helpers.h"

// Enums and Structs
enum class ShotType { DEFENSIVE, DRIVE, CUT, PULL, SWEEP };
enum class BowlingStyle { FAST, MEDIUM, SPIN };

struct PlayerStats {
    int matches = 0;
    float battingAverage = 0.0f;
    float bowlingAverage = 0.0f;
    int highestScore = 0;
    int wickets = 0;
};

// Base Player Class
class Player {
protected:
    std::string name;
    Vector2 position;
    float rotation;
    Color color;
    float speed;
    PlayerStats stats;
    float stamina;
    float maxStamina;

public:
    Player(const std::string& n, Vector2 pos, Color c)
        : name(n), position(pos), rotation(0.0f), color(c), speed(5.0f), stamina(100.0f), maxStamina(100.0f) {
    }

    virtual void Update() = 0;
    virtual void Draw() = 0;

    void UpdateStamina(float amount) {
        stamina = Clamp(stamina + amount, 0.0f, maxStamina);
    }

    float GetStamina() const { return stamina; }
    Vector2 GetPosition() const { return position; }
    void SetPosition(Vector2 pos) { position = pos; }
    const PlayerStats& GetStats() const { return stats; }
};

// Batsman Class
class Batsman : public Player {
private:
    float batAngle;
    bool isStriking;
    Rectangle hitBox;
    ShotType currentShot;
    float shotPower;
    float timing;
    std::map<ShotType, float> shotProficiency;

public:
    Batsman(const std::string& name, Vector2 pos)
        : Player(name, pos, BLUE), batAngle(0.0f), isStriking(false), currentShot(ShotType::DEFENSIVE), shotPower(0.0f), timing(0.0f) {
        hitBox = { position.x - 10, position.y - 10, 20, 20 };
        shotProficiency[ShotType::DEFENSIVE] = 0.8f;
        shotProficiency[ShotType::DRIVE] = 0.7f;
        shotProficiency[ShotType::CUT] = 0.6f;
        shotProficiency[ShotType::PULL] = 0.6f;
        shotProficiency[ShotType::SWEEP] = 0.5f;
    }

    void Update() override {
        if (IsKeyPressed(KEY_ONE)) currentShot = ShotType::DEFENSIVE;
        if (IsKeyPressed(KEY_TWO)) currentShot = ShotType::DRIVE;
        if (IsKeyPressed(KEY_THREE)) currentShot = ShotType::CUT;
        if (IsKeyPressed(KEY_FOUR)) currentShot = ShotType::PULL;
        if (IsKeyPressed(KEY_FIVE)) currentShot = ShotType::SWEEP;

        if (IsKeyDown(KEY_LEFT)) batAngle -= 3.0f;
        if (IsKeyDown(KEY_RIGHT)) batAngle += 3.0f;

        if (IsKeyDown(KEY_SPACE)) {
            shotPower = std::min(shotPower + 2.0f, 100.0f);
        }
        else if (shotPower > 0) {
            timing = GetRandomValue(0, 100) / 100.0f;
            isStriking = true;
        }

        if (isStriking) {
            UpdateStamina(-shotPower * 0.1f);
        }

        batAngle = fmod(batAngle + 360.0f, 360.0f);
        hitBox.x = position.x - 10;
        hitBox.y = position.y - 10;
    }

    void Draw() override {
        DrawCircleV(position, 10, color);
        Vector2 batEnd = { position.x + cosf(batAngle * DEG2RAD) * 30, position.y + sinf(batAngle * DEG2RAD) * 30 };
        DrawLineEx(position, batEnd, 4, BROWN);

        DrawText(GetShotTypeName(currentShot).c_str(), position.x - 30, position.y - 30, 16, BLACK);
        if (shotPower > 0) {
            DrawRectangle(position.x - 25, position.y - 40, 50 * (shotPower / 100.0f), 5, RED);
            DrawRectangleLines(position.x - 25, position.y - 40, 50, 5, BLACK);
        }

        DrawRectangle(position.x - 25, position.y - 50, 50 * (stamina / maxStamina), 5, GREEN);
        DrawRectangleLines(position.x - 25, position.y - 50, 50, 5, BLACK);

        DrawText(name.c_str(), position.x - 20, position.y + 20, 16, BLACK);
    }

    std::string GetShotTypeName(ShotType shot) const {
        switch (shot) {
        case ShotType::DEFENSIVE: return "Defensive";
        case ShotType::DRIVE: return "Drive";
        case ShotType::CUT: return "Cut";
        case ShotType::PULL: return "Pull";
        case ShotType::SWEEP: return "Sweep";
        default: return "Unknown";
        }
    }

    Vector2 CalculateHitDirection() const {
        Vector2 baseDir = { cosf(batAngle * DEG2RAD), sinf(batAngle * DEG2RAD) };
        float proficiency = shotProficiency.at(currentShot);
        float accuracy = proficiency * (1.0f - fabs(0.5f - timing));
        float angle = atan2f(baseDir.y, baseDir.x);
        angle += (GetRandomValue(-100, 100) / 100.0f) * (1.0f - accuracy) * 0.5f;
        return { cosf(angle), sinf(angle) };
    }

    float GetShotPower() const { return shotPower; }
    void ResetShot() {
        shotPower = 0.0f;
        isStriking = false;
    }
};

// Bowler Class
class Bowler : public Player {
private:
    float powerMeter;
    bool isPoweringUp;
    BowlingStyle style;
    float accuracy;
    float spin;
    std::vector<Vector2> previousDeliveries;

public:
    Bowler(const std::string& name, Vector2 pos, BowlingStyle bs = BowlingStyle::MEDIUM)
        : Player(name, pos, RED), powerMeter(0.0f), isPoweringUp(false), style(bs), accuracy(0.8f), spin(0.5f) {
        previousDeliveries.reserve(6);
    }

    void Update() override {
        if (IsKeyDown(KEY_SPACE) && stamina > 20.0f) {
            isPoweringUp = true;
            powerMeter += 2.0f;
            if (powerMeter > 100.0f) powerMeter = 100.0f;
        }
        else if (isPoweringUp) {
            isPoweringUp = false;
            UpdateStamina(-powerMeter * 0.2f);
        }

        if (IsKeyPressed(KEY_F)) style = BowlingStyle::FAST;
        if (IsKeyPressed(KEY_M)) style = BowlingStyle::MEDIUM;
        if (IsKeyPressed(KEY_S)) style = BowlingStyle::SPIN;

        UpdateStamina(0.1f);
    }

    void Draw() override {
        DrawCircleV(position, 10, color);
        if (isPoweringUp) {
            DrawRectangle(position.x - 25, position.y - 30, 50 * (powerMeter / 100.0f), 5, GREEN);
            DrawRectangleLines(position.x - 25, position.y - 30, 50, 5, BLACK);
        }

        DrawRectangle(position.x - 25, position.y - 40, 50 * (stamina / maxStamina), 5, BLUE);
        DrawRectangleLines(position.x - 25, position.y - 40, 50, 5, BLACK);

        DrawText(GetBowlingStyleName(style).c_str(), position.x - 20, position.y - 50, 16, BLACK);
        DrawText(name.c_str(), position.x - 20, position.y + 20, 16, BLACK);

        for (const auto& pos : previousDeliveries) {
            DrawCircleV(pos, 2, GRAY);
        }
    }

    std::string GetBowlingStyleName(BowlingStyle bs) const {
        switch (bs) {
        case BowlingStyle::FAST: return "Fast";
        case BowlingStyle::MEDIUM: return "Medium";
        case BowlingStyle::SPIN: return "Spin";
        default: return "Unknown";
        }
    }

    void RecordDelivery(Vector2 pos) {
        previousDeliveries.push_back(pos);
        if (previousDeliveries.size() > 6) {
            previousDeliveries.erase(previousDeliveries.begin());
        }
    }

    Vector2 CalculateBallTrajectory(Vector2 target) const {
        Vector2 direction = { target.x - position.x, target.y - position.y };
        float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
        if (length > 0) {
            direction.x /= length;
            direction.y /= length;
        }

        float variationAngle = (1.0f - accuracy) * (GetRandomValue(-100, 100) / 100.0f) * PI * 0.2f;
        if (style == BowlingStyle::SPIN) {
            variationAngle += spin * sinf(GetTime()) * 0.5f;
        }

        float angle = atan2f(direction.y, direction.x) + variationAngle;
        return { cosf(angle), sinf(angle) };
    }

    float GetPower() const { return powerMeter; }
    void ResetPower() { powerMeter = 0.0f; }
    BowlingStyle GetStyle() const { return style; }
};

// Ball Class
class Ball {
private:
    Vector2 position;
    Vector2 velocity;
    float radius;
    bool isActive;
    float spin;
    float swing;
    std::vector<Vector2> trajectory;

public:
    Ball() : position({ 0, 0 }), velocity({ 0, 0 }), radius(5.0f), isActive(false), spin(0.0f), swing(0.0f) {}

    void Launch(Vector2 pos, Vector2 dir, float power, BowlingStyle style) {
        position = pos;
        velocity = { dir.x * power * 0.5f, dir.y * power * 0.5f };
        isActive = true;
        trajectory.clear();

        switch (style) {
        case BowlingStyle::FAST:
            swing = GetRandomValue(-100, 100) / 100.0f * 0.3f;
            spin = 0.1f;
            break;
        case BowlingStyle::MEDIUM:
            swing = GetRandomValue(-100, 100) / 100.0f * 0.2f;
            spin = 0.2f;
            break;
        case BowlingStyle::SPIN:
            swing = 0.1f;
            spin = GetRandomValue(50, 100) / 100.0f * 0.5f;
            break;
        }
    }

    void Update() {
        if (!isActive) return;

        trajectory.push_back(position);
        if (trajectory.size() > 50) {
            trajectory.erase(trajectory.begin());
        }

        velocity.x += swing * sinf(GetTime() * 5) * 0.1f;
        velocity = {
            velocity.x * cosf(spin) - velocity.y * sinf(spin),
            velocity.x * sinf(spin) + velocity.y * cosf(spin)
        };

        position = { position.x + velocity.x, position.y + velocity.y };
        velocity = { velocity.x * 0.98f, velocity.y * 0.98f };

        float length = sqrtf(velocity.x * velocity.x + velocity.y * velocity.y);
        if (length < 0.1f) {
            isActive = false;
        }
    }

    void Draw() {
        if (!isActive) return;

        DrawCircleV(position, radius, WHITE);
        if (fabs(spin) > 0.1f) {
            DrawCircleLines(position.x, position.y, radius + 2, RED);
        }
    }

    bool IsActive() const { return isActive; }
    Vector2 GetPosition() const { return position; }
    void SetActive(bool active) { isActive = active; }
    float GetSpin() const { return spin; }
    float GetSwing() const { return swing; }
};

// Field Class
class Field {
private:
    Rectangle bounds;
    Vector2 pitchStart;
    Vector2 pitchEnd;
    std::vector<Vector2> fieldingPositions;
    float moisture;
    float friction;
    bool isRaining;
    std::vector<Vector2> raindrops;
    float timeOfDay;
    float windSpeed;
    Vector2 windDirection;

public:
    Field(float width, float height)
        : bounds({ 0, 0, width, height }),
        pitchStart({ width / 2, height * 0.7f }),
        pitchEnd({ width / 2, height * 0.3f }),
        moisture(0.0f),
        friction(1.0f),
        isRaining(false),
        timeOfDay(12.0f),
        windSpeed(0.0f) {
        fieldingPositions = {
            {width * 0.3f, height * 0.3f},
            {width * 0.7f, height * 0.3f},
            {width * 0.5f, height * 0.2f},
            {width * 0.2f, height * 0.5f},
            {width * 0.8f, height * 0.5f},
            {width * 0.1f, height * 0.3f},
            {width * 0.9f, height * 0.3f},
            {width * 0.5f, height * 0.1f},
            {width * 0.2f, height * 0.2f}
        };
        windDirection = { 1.0f, 0.0f };
    }

    void UpdateWeather() {
        timeOfDay += GetFrameTime() * 0.1f;
        if (timeOfDay >= 24.0f) timeOfDay = 0.0f;

        if (GetRandomValue(0, 1000) < 5) {
            isRaining = !isRaining;
        }

        if (isRaining) {
            moisture = Clamp(moisture + 0.001f, 0.0f, 1.0f);
            if (GetRandomValue(0, 100) < 30) {
                Vector2 newDrop = {
                    static_cast<float>(GetRandomValue(0, static_cast<int>(bounds.width))),
                    static_cast<float>(GetRandomValue(0, static_cast<int>(bounds.height)))
                };
                raindrops.push_back(newDrop);
            }
        }
        else {
            moisture = Clamp(moisture - 0.0005f, 0.0f, 1.0f);
        }

        if (GetRandomValue(0, 1000) < 10) {
            float angle = GetRandomValue(0, 360) * DEG2RAD;
            windDirection = { cosf(angle), sinf(angle) };
            windSpeed = GetRandomValue(0, 100) / 100.0f;
        }

        while (raindrops.size() > 100) {
            raindrops.erase(raindrops.begin());
        }
    }

    void Draw() {
        Color grassColor = {
            static_cast<unsigned char>(50 + (1.0f - moisture) * 50),
            static_cast<unsigned char>(150 + (1.0f - moisture) * 50),
            static_cast<unsigned char>(50),
            255
        };
        DrawRectangle(bounds.x, bounds.y, bounds.width, bounds.height, grassColor);

        Color pitchColor = {
            static_cast<unsigned char>(200 + moisture * 20),
            static_cast<unsigned char>(180 + moisture * 20),
            static_cast<unsigned char>(140 + moisture * 20),
            255
        };
        DrawLineEx(pitchStart, pitchEnd, 20, pitchColor);

        float creaseWidth = 60.0f;
        Vector2 creaseStart = { pitchStart.x - creaseWidth / 2, pitchStart.y };
        Vector2 creaseEnd = { pitchStart.x + creaseWidth / 2, pitchStart.y };
        DrawLineEx(creaseStart, creaseEnd, 2, WHITE);

        creaseStart = { pitchEnd.x - creaseWidth / 2, pitchEnd.y };
        creaseEnd = { pitchEnd.x + creaseWidth / 2, pitchEnd.y };
        DrawLineEx(creaseStart, creaseEnd, 2, WHITE);

        DrawRectangleLinesEx(bounds, 5, WHITE);

        for (const auto& pos : fieldingPositions) {
            DrawCircleV(pos, 3, GRAY);
        }

        if (isRaining) {
            for (const auto& raindrop : raindrops) {
                DrawLineEx(
                    raindrop,
                    { raindrop.x + windDirection.x * windSpeed * 2, raindrop.y + 5 },
                    1,
                    Fade(SKYBLUE, 0.5f)
                );
            }
        }

        DrawLineEx(
            { 50, 50 },
            { 50 + windDirection.x * windSpeed * 10, 50 + windDirection.y * windSpeed * 10 },
            2,
            WHITE
        );

        char timeStr[32];
        sprintf_s(timeStr, "Time: %02d:%02d",
            static_cast<int>(timeOfDay),
            static_cast<int>((timeOfDay - static_cast<int>(timeOfDay)) * 60));
        DrawText(timeStr, 10, 10, 20, WHITE);
        DrawText(isRaining ? "Weather: Raining" : "Weather: Clear", 10, 35, 20, WHITE);
    }

    float GetMoisture() const { return moisture; }
    float GetFriction() const { return friction; }
    bool IsRaining() const { return isRaining; }
    float GetTimeOfDay() const { return timeOfDay; }
    float GetWindSpeed() const { return windSpeed; }
    Vector2 GetWindDirection() const { return windDirection; }
    Vector2 GetPitchStart() const { return pitchStart; }
    Vector2 GetPitchEnd() const { return pitchEnd; }
    std::vector<Vector2> GetFieldingPositions() const { return fieldingPositions; }
    float GetBallSpeedModifier() const {
        return friction * (1.0f - moisture * 0.3f);
    }
    float GetBallSpinModifier() const {
        return 1.0f + moisture * 0.5f;
    }

    Vector2 AdjustFieldingPosition(Vector2 basePos) const {
        Vector2 adjusted = {
            basePos.x + windDirection.x * windSpeed * 20.0f,
            basePos.y + windDirection.y * windSpeed * 20.0f
        };

        adjusted.x = Clamp(adjusted.x, bounds.x, bounds.x + bounds.width);
        adjusted.y = Clamp(adjusted.y, bounds.y, bounds.y + bounds.height);
        return adjusted;
    }
};

// Fielder Class
class Fielder : public Player {
private:
    float reactionTime;
    float catchingAbility;

public:
    Fielder(const std::string& name, Vector2 pos)
        : Player(name, pos, GREEN),
        reactionTime(static_cast<float>(GetRandomValue(70, 95)) / 100.0f),
        catchingAbility(static_cast<float>(GetRandomValue(75, 95)) / 100.0f) {
    }

    void Update() override {
        UpdateStamina(0.1f);
    }

    void Draw() override {
        DrawCircleV(position, 10, color);
        DrawText(name.c_str(), position.x - 20, position.y + 20, 16, BLACK);
        DrawRectangle(position.x - 25, position.y - 40, 50 * (stamina / maxStamina), 5, BLUE);
        DrawRectangleLines(position.x - 25, position.y - 40, 50, 5, BLACK);
    }

    float GetReactionTime() const { return reactionTime; }
    float GetCatchingAbility() const { return catchingAbility; }
};

// GameState Class
class GameState {
private:
    std::unique_ptr<Field> field;
    std::unique_ptr<Ball> ball;
    std::unique_ptr<Batsman> batsman;
    std::unique_ptr<Bowler> bowler;
    std::vector<std::unique_ptr<Fielder>> fielders;
    enum class State {
        MENU,
        TEAM_SELECTION,
        MATCH_START,
        BOWLING,
        BALL_IN_PLAY,
        RESETTING,
        REVIEW,
        MATCH_END
    };
    State currentState;
    struct MatchStatistics {
        int totalOvers;
        int targetScore;
        std::vector<int> overScores;
        std::vector<std::pair<int, int>> partnerships;
        std::vector<int> wickets;
        float currentRunRate;
        float requiredRunRate;

        MatchStatistics() : totalOvers(0), targetScore(0), currentRunRate(0.0f), requiredRunRate(0.0f) {}
    } matchStats;

    struct ReplayFrame {
        Vector2 ballPos;
        Vector2 batsmanPos;
        float batAngle;
        std::vector<Vector2> fielderPositions;
    };

    std::queue<ReplayFrame> replayBuffer;
    bool isReplayMode;
    Rectangle menuButtons[4];
    bool showHotkeys;
    float messageTimer;
    std::string statusMessage;

public:
    GameState() {
        InitializeGame();
    }

    void InitializeGame() {
        field = std::make_unique<Field>(800, 600);
        ball = std::make_unique<Ball>();
        batsman = std::make_unique<Batsman>("Batsman", field->GetPitchStart());
        bowler = std::make_unique<Bowler>("Bowler", field->GetPitchEnd());

        fielders.clear();
        auto positions = field->GetFieldingPositions();
        for (size_t i = 0; i < positions.size(); i++) {
            fielders.push_back(std::make_unique<Fielder>(
                "Fielder " + std::to_string(i + 1),
                positions[i]
            ));
        }

        currentState = State::MENU;
        isReplayMode = false;
        showHotkeys = true;
        messageTimer = 0.0f;

        float buttonWidth = 200;
        float buttonHeight = 50;
        float startY = 200;
        for (int i = 0; i < 4; i++) {
            menuButtons[i] = Rectangle{
                300, startY + i * (buttonHeight + 20),
                buttonWidth, buttonHeight
            };
        }
    }

    void Update() {
        field->UpdateWeather();

        if (isReplayMode) {
            UpdateReplay();
            return;
        }

        switch (currentState) {
        case State::MENU:
            UpdateMenu();
            break;
        case State::TEAM_SELECTION:
            UpdateTeamSelection();
            break;
        case State::MATCH_START:
            UpdateMatchStart();
            break;
        case State::BOWLING:
            UpdateBowling();
            break;
        case State::BALL_IN_PLAY:
            UpdateBallInPlay();
            break;
        case State::RESETTING:
            UpdateResetting();
            break;
        case State::REVIEW:
            UpdateReview();
            break;
        case State::MATCH_END:
            UpdateMatchEnd();
            break;
        }

        if (messageTimer > 0) {
            messageTimer -= GetFrameTime();
        }

        if (currentState == State::BALL_IN_PLAY) {
            RecordReplayFrame();
        }
    }

    void UpdateMenu() {
        if (IsKeyPressed(KEY_SPACE)) {
            currentState = State::TEAM_SELECTION;
            ShowMessage("Select Teams", 2.0f);
        }
    }

    void UpdateTeamSelection() {
        if (IsKeyPressed(KEY_ENTER)) {
            currentState = State::MATCH_START;
            ShowMessage("Match Starting", 2.0f);
        }
    }

    void UpdateMatchStart() {
        matchStats = MatchStatistics();
        matchStats.totalOvers = 20;
        currentState = State::BOWLING;
    }

    void UpdateBowling() {
        bowler->Update();

        if (IsKeyReleased(KEY_SPACE) && bowler->GetPower() > 0) {
            Vector2 target = batsman->GetPosition();
            Vector2 direction = bowler->CalculateBallTrajectory(target);
            ball->Launch(bowler->GetPosition(), direction, bowler->GetPower(), bowler->GetStyle());
            bowler->ResetPower();
            currentState = State::BALL_IN_PLAY;
            bowler->RecordDelivery(target);
        }
    }

    void UpdateBallInPlay() {
        ball->Update();
        batsman->Update();

        for (auto& fielder : fielders) {
            fielder->Update();

            if (Vector2Distance(fielder->GetPosition(), ball->GetPosition()) < 20 && ball->IsActive()) {
                HandleWicket("Caught");
            }
        }

        if (CheckCollisionCircleRec(ball->GetPosition(), 5.0f, { batsman->GetPosition().x - 10, batsman->GetPosition().y - 10, 20, 20 })) {
            HandleShot();
        }

        if (!ball->IsActive()) {
            currentState = State::RESETTING;
        }
    }

    void UpdateResetting() {
        bowler->SetPosition(field->GetPitchEnd());

        if (IsKeyPressed(KEY_ENTER)) {
            currentState = State::BOWLING;
        }

        if (IsKeyPressed(KEY_R)) {
            isReplayMode = true;
        }
    }

    void UpdateReview() {
        if (IsKeyPressed(KEY_SPACE)) {
            currentState = State::RESETTING;
        }
    }

    void UpdateMatchEnd() {
        if (IsKeyPressed(KEY_SPACE)) {
            InitializeGame();
        }
    }

    void UpdateReplay() {
        if (IsKeyPressed(KEY_R) || replayBuffer.empty()) {
            isReplayMode = false;
            return;
        }

        if (GetFrameTime() > 0.05f) {
            replayBuffer.pop();
        }
    }

    void HandleShot() {
        Vector2 hitDir = batsman->CalculateHitDirection();
        float power = batsman->GetShotPower();
        ball->Launch(ball->GetPosition(), hitDir, power, BowlingStyle::MEDIUM);

        int runs = CalculateRuns(ball->GetPosition());
        ShowMessage("Runs: " + std::to_string(runs), 1.0f);
        batsman->ResetShot();
    }

    void HandleWicket(const std::string& type) {
        ball->SetActive(false);
        ShowMessage("WICKET! - " + type, 2.0f);
    }

    int CalculateRuns(Vector2 ballPos) {
        float distance = Vector2Distance(field->GetPitchStart(), ballPos);
        float maxDistance = Vector2Distance(field->GetPitchStart(), { 0, 0 });

        if (distance > maxDistance * 0.9f) return 6;
        if (distance > maxDistance * 0.7f) return 4;

        int runs = 1;
        for (const auto& fielder : fielders) {
            if (Vector2Distance(fielder->GetPosition(), ballPos) < 50.0f) {
                return runs;
            }
            runs = std::min(runs + 1, 3);
        }

        return runs;
    }

    void RecordReplayFrame() {
        ReplayFrame frame;
        frame.ballPos = ball->GetPosition();
        frame.batsmanPos = batsman->GetPosition();

        std::vector<Vector2> fielderPos;
        for (const auto& fielder : fielders) {
            fielderPos.push_back(fielder->GetPosition());
        }

        frame.fielderPositions = fielderPos;
        replayBuffer.push(frame);

        if (replayBuffer.size() > 300) {
            replayBuffer.pop();
        }
    }

    void ShowMessage(const std::string& msg, float duration) {
        statusMessage = msg;
        messageTimer = duration;
    }

    void Draw() {
        field->Draw();

        if (isReplayMode) {
            DrawReplay();
        }
        else {
            switch (currentState) {
            case State::MENU:
                DrawMenu();
                break;
            case State::TEAM_SELECTION:
                DrawTeamSelection();
                break;
            case State::MATCH_START:
            case State::BOWLING:
            case State::BALL_IN_PLAY:
            case State::RESETTING:
                DrawMatch();
                break;
            case State::REVIEW:
                DrawReview();
                break;
            case State::MATCH_END:
                DrawMatchEnd();
                break;
            }
        }

        if (messageTimer > 0) {
            DrawText(statusMessage.c_str(), 400 - MeasureText(statusMessage.c_str(), 30) / 2, 50, 30, WHITE);
        }

        if (showHotkeys) {
            DrawHotkeys();
        }
    }

    void DrawMenu() {
        const char* menuItems[] = {
            "New Match",
            "Tournament",
            "Settings",
            "Exit"
        };

        for (int i = 0; i < 4; i++) {
            DrawRectangleRec(menuButtons[i], DARKGRAY);
            DrawText(menuItems[i], menuButtons[i].x + 20, menuButtons[i].y + 15, 20, WHITE);
        }
    }

    void DrawTeamSelection() {
        DrawText("Select Teams", 350, 50, 30, WHITE);
    }

    void DrawMatch() {
        bowler->Draw();
        batsman->Draw();
        ball->Draw();

        for (auto& fielder : fielders) {
            fielder->Draw();
        }

        DrawMatchStats();
    }

    void DrawReplay() {
        if (!replayBuffer.empty()) {
            const ReplayFrame& frame = replayBuffer.front();
            DrawCircleV(frame.ballPos, 5, WHITE);
            DrawCircleV(frame.batsmanPos, 10, BLUE);

            for (const auto& pos : frame.fielderPositions) {
                DrawCircleV(pos, 10, GREEN);
            }

            DrawText("REPLAY", 350, 50, 30, YELLOW);
        }
    }

    void DrawMatchStats() {
        char statsText[100];
        sprintf_s(statsText, "RR: %.1f  RRR: %.1f", matchStats.currentRunRate, matchStats.requiredRunRate);
        DrawText(statsText, 10, 550, 20, WHITE);
    }

    void DrawHotkeys() {
        const char* hotkeys[] = {
            "SPACE - Bowl/Bat",
            "R - Replay",
            "H - Toggle Help",
            "ESC - Menu"
        };

        for (int i = 0; i < 4; i++) {
            DrawText(hotkeys[i], 600, 20 + i * 20, 16, LIGHTGRAY);
        }
    }

    void DrawReview() {
        DrawText("Review Mode", 350, 250, 40, WHITE);
    }

    void DrawMatchEnd() {
        DrawText("Match Complete!", 300, 250, 40, WHITE);
        DrawText("Press SPACE to return to menu", 250, 350, 20, WHITE);
    }
};

// Main Function
int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Cricket Pro 2025");
    SetTargetFPS(60);

    GameState game;

    while (!WindowShouldClose()) {
        game.Update();
        BeginDrawing();
        ClearBackground(RAYWHITE);
        game.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
