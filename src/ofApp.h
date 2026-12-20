#pragma once

#include "ofMain.h"
#include "ofxMotion2D.h"
#include "ofxMotion3D.h"

#include <memory>
#include <vector>
#include <functional>

// A 3D object animated by ofxMotion3D.
// ofxMotion3D has no draw(), so the app draws the shape at getPos().
struct Part3D {
	enum class Shape { BOX, SPHERE, CONE };

	std::unique_ptr<ofxMotion3D> motion;
	Shape shape = Shape::BOX;
	ofColor color;
	float size = 40.0f;
	glm::vec3 spinAxis = glm::vec3(0, 1, 0);
	float spinSpeed = 0.0f;  // degrees per second
	float startTime = 0.0f;
};

// A group of motions spawned by a single click or key press.
struct Effect {
	std::vector<std::unique_ptr<ofxMotion2D>> parts;
	std::vector<Part3D> parts3d;

	// An effect is alive while at least one of its parts is still animating.
	bool isAlive() const {
		for (const auto& p : parts) {
			if (p->getStateMotionTransform() == MotionBase::RUNNING ||
				p->getStateMotionColor() == MotionBase::RUNNING) {
				return true;
			}
		}
		for (const auto& p : parts3d) {
			if (p.motion->getStateMotionTransform() == MotionBase::RUNNING ||
				p.motion->getStateMotionColor() == MotionBase::RUNNING) {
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
	void fireflies(Effect& e, glm::vec2 pos);

	// 3D animation variations (ofxMotion3D)
	void tunnel(Effect& e, glm::vec2 pos);
	void explode3d(Effect& e, glm::vec2 pos);
	void ring3d(Effect& e, glm::vec2 pos);
	void sink(Effect& e, glm::vec2 pos);
	void draw3d(const Part3D& p);

	std::vector<std::function<void(Effect&, glm::vec2)>> variations;
	std::vector<Effect> effects;

	ofxMotion2D background;
	std::vector<ofColor> palette;
	ofColor bgColorTarget;

	// Keys assigned to the variations, in this order
	const std::string keyOrder = "qwertyuiopasdfghjkl";

	float now = 0.0f, delta = 0.0f, fps = 60.0f;
	const size_t maxEffects = 64;
};
