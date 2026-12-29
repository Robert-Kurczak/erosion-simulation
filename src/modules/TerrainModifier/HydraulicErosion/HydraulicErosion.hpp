#pragma once

#include "../ITerrainModifier.hpp"
#include "InputController/IInputController.hpp"
#include "RandomNumberGenerator/IRandomNumberGenerator.hpp"
#include "WaterDroplet/WaterDroplet.hpp"

#include <array>

class HydraulicErosion : public ITerrainModifier {
private:
    static constexpr float EROSION_RATE_ = 0.01f;
    static constexpr float DEPOSITION_RATE_ = 0.75f;
    static constexpr float EVAPORATION_RATE_ = 0.10f;
    static constexpr float CAPACITY_FACTOR_ = 2.00f;
    static constexpr float GRAVITATIONAL_ACCELERATION_ = 9.81f;
    static constexpr float DRAG_COEFFICIENT_ = 0.65f;
    static constexpr float DROPLET_MASS_FACTOR_ = 1.00f;

    static constexpr std::array<std::array<float, 5>, 5> BRUSH_WEIGHTS_ {
        {{{0.02, 0.02, 0.03, 0.02, 0.02}},
         {{0.02, 0.06, 0.07, 0.06, 0.02}},
         {{0.03, 0.07, 0.12, 0.07, 0.03}},
         {{0.02, 0.06, 0.07, 0.06, 0.02}},
         {{0.02, 0.02, 0.03, 0.02, 0.02}}}
    };

    IRandomNumberGenerator& randomNumberGenerator_;
    IInputController& inputController_;

    bool drawRain = false;

    Vector2 calculateGradient(
        const Vector2& position,
        const TerrainData& terrainData
    ) const;

    WaterDroplet getDerivatives(
        const Vector2& position,
        const Vector2& velocity,
        const TerrainData& terrainData
    );

    WaterDroplet getNextDropletState(
        const WaterDroplet& droplet,
        const TerrainData& terrainData,
        float timeStep
    );

    void transformWithBrush(
        const Vector2& worldPosition,
        float delta,
        TerrainData& terrainData
    );

    void moveSedimentDown(
        const WaterDroplet& previousState,
        WaterDroplet& nextState,
        TerrainData& terrainData,
        float deltaHeight,
        float deltaTime
    );

    void moveSedimentUp(
        const WaterDroplet& previousState,
        WaterDroplet& nextState,
        TerrainData& terrainData,
        float deltaHeight
    );

    void transportSediment(
        const WaterDroplet& previousState,
        WaterDroplet& nextState,
        TerrainData& terrainData,
        float deltaTime
    );

    void drawDroplet(
        const WaterDroplet& droplet,
        TerrainData& terrainData
    );

public:
    HydraulicErosion(
        IRandomNumberGenerator& randomNumberGenerator,
        IInputController& inputController
    );

    virtual void modify(TerrainData& terrainData) override;
};