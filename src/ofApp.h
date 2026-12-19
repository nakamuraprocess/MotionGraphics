#pragma once

#include "ofMain.h"
#include "ofxMotion2D.h"

#include <memory>
#include <vector>
#include <functional>

// A group of motions spawned by a single click or key press.
struct Effect {
	std::vector<std::unique_ptr<ofxMotion2D>> parts;

	// An effect is alive while at least one of its parts is still animating.
	bool isAlive() const {
		for (const auto& p : parts) {
			if (p->getStateMotionTransform() == MotionBase::RUNNING ||
				p->getStateMotionColor() == MotionBase::RUNNING) {
				return true;
			}
		}
		return false;
	}
};

class ofApp : public ofBaseApp {
public:
	void setup();
	void update();
	void draw();

	void keyPressed(int key);
	void mousePressed(int x, int y, int button);

private:
	// Spawns a random (or specified) animation at the given position.
	void trigger(glm::vec2 pos, int variation = -1);
	void changeBackground();
	ofColor pickColor();

	// Shows the motion at full alpha for "hold" seconds, then fades out.
	void fade(ofxMotion2D& m, float hold, float out);

	// Animation variations
	void burst(Effect& e, glm::vec2 pos);
	void pop(Effect& e, glm::vec2 pos);
	void orbit(Effect& e, glm::vec2 pos);
	void train(Effect& e, glm::vec2 pos);
	void propeller(Effect& e, glm::vec2 pos);
	void bounceRow(Effect& e, glm::vec2 pos);
	void confetti(Effect& e, glm::vec2 pos);
	void curves(Effect& e, glm::vec2 pos);
	void curtain(Effect& e, glm::vec2 pos);
	void spiral(Effect& e, glm::vec2 pos);
	void rain(Effect& e, glm::vec2 pos);

	std::vector<std::function<void(Effect&, glm::vec2)>> variations;
	std::vector<Effect> effects;

	ofxMotion2D background;
	std::vector<ofColor> palette;
	ofColor bgColorTarget;

	float now = 0.0f, delta = 0.0f, fps = 60.0f;
	const size_t maxEffects = 64;
};
