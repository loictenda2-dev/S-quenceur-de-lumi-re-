#include "LightSequencer.h"
#include <algorithm>
#include <cmath>

LightSequencer::LightSequencer(int count)
    : running(false),
      currentStep(0),
      stepCount(count),
      bpm(120.0f),
      stepDuration(0.5f),
      elapsedTime(0.0f)
{
    updateStepDuration();
}

void LightSequencer::updateStepDuration() {
    stepDuration = 60.0f / bpm;
}

void LightSequencer::updateColorAnimations(float deltaTime) {
    for (auto& light : lights) {
        if (!light.colorAnimation) continue;
        
        light.colorAnimationTime += deltaTime * light.speedMultiplier;
        
        float t = 0.5f * (1.0f + std::sin(light.colorAnimationTime * 2.0f));
        
        for (int i = 0; i < 3; ++i) {
            light.color[i] = light.color[i] * (1.0f - 0.1f) + light.targetColor[i] * 0.1f;
            light.color[i] += 0.1f * std::sin(light.colorAnimationTime * (i + 1));
            light.color[i] = std::max(0.0f, std::min(1.0f, light.color[i]));
        }
    }
}

void LightSequencer::toggleRunning() {
    running = !running;
}

void LightSequencer::nextStep() {
    currentStep = (currentStep + 1) % stepCount;
}

void LightSequencer::update(float deltaTime) {
    updateColorAnimations(deltaTime);
    
    if (!running) return;

    elapsedTime += deltaTime;
    if (elapsedTime >= stepDuration) {
        elapsedTime = 0.0f;
        nextStep();
    }
}

int LightSequencer::getStepCount() const {
    return stepCount;
}

int LightSequencer::getCurrentStep() const {
    return currentStep;
}

bool LightSequencer::isStepActive(int step) const {
    if (step < 0 || step >= (int)lights.size()) return false;
    return lights[step].active;
}

void LightSequencer::toggleStep(int step) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].active = !lights[step].active;
}

void LightSequencer::setStepColor(int step, float r, float g, float b) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].color = {r, g, b};
}

std::array<float, 3> LightSequencer::getStepColor(int step) const {
    if (step < 0 || step >= (int)lights.size()) 
        return {1.0f, 1.0f, 1.0f};
    return lights[step].color;
}

void LightSequencer::setStepColorAnimation(int step, bool enabled) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].colorAnimation = enabled;
    if (enabled) {
        lights[step].colorAnimationTime = 0.0f;
    }
}

bool LightSequencer::getStepColorAnimation(int step) const {
    if (step < 0 || step >= (int)lights.size()) return false;
    return lights[step].colorAnimation;
}

void LightSequencer::setStepTargetColor(int step, float r, float g, float b) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].targetColor = {r, g, b};
}

void LightSequencer::setStepIntensity(int step, float intensity) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].intensity = std::max(0.0f, std::min(1.0f, intensity));
}

float LightSequencer::getStepIntensity(int step) const {
    if (step < 0 || step >= (int)lights.size()) return 1.0f;
    return lights[step].intensity;
}

void LightSequencer::setStepPosition(int step, float x, float y) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].x = x;
    lights[step].y = y;
}

std::array<float, 2> LightSequencer::getStepPosition(int step) const {
    if (step < 0 || step >= (int)lights.size()) 
        return {0.0f, 0.0f};
    return {lights[step].x, lights[step].y};
}

void LightSequencer::setStepSize(int step, float size) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].size = std::max(5.0f, std::min(50.0f, size));
}

float LightSequencer::getStepSize(int step) const {
    if (step < 0 || step >= (int)lights.size()) return 20.0f;
    return lights[step].size;
}

void LightSequencer::setStepSpeed(int step, float speed) {
    if (step < 0 || step >= (int)lights.size()) return;
    lights[step].speedMultiplier = std::max(0.1f, std::min(5.0f, speed));
}

float LightSequencer::getStepSpeed(int step) const {
    if (step < 0 || step >= (int)lights.size()) return 1.0f;
    return lights[step].speedMultiplier;
}

void LightSequencer::setBPM(float newBpm) {
    bpm = std::max(30.0f, std::min(300.0f, newBpm));
    updateStepDuration();
}

float LightSequencer::getBPM() const {
    return bpm;
}

void LightSequencer::addLight(float x, float y) {
    if ((int)lights.size() < 32) {
        LightSource light;
        light.x = x;
        light.y = y;
        // Couleur blanche par défaut - l'utilisateur change dans Paramètres
        
        lights.push_back(light);
        stepCount = (int)lights.size();
    }
}

void LightSequencer::removeLight(int index) {
    if (index >= 0 && index < (int)lights.size() && lights.size() > 1) {
        lights.erase(lights.begin() + index);
        stepCount = (int)lights.size();
        if (currentStep >= stepCount) currentStep = 0;
    }
}

int LightSequencer::getLightCount() const {
    return (int)lights.size();
}

const std::vector<LightSource>& LightSequencer::getLights() const {
    return lights;
}

bool LightSequencer::isRunning() const {
    return running;
}