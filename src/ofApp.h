#pragma once

#include "ofMain.h"
#include "ofxMotion2D.h"
#include "ofxMotion3D.h"

#include <memory>
#include <vector>
#include <functional>

// A group of motions spawned by a single click or key press.
// Each part is removed when ofxMotion2D/3D::isAlive() becomes false,
// and the effect is removed when it has no parts left.
struct Effect {
	std::vector<std::unique_ptr<ofxMotion2D>> parts;
	std::vector<std::unique_ptr<ofxMotion3D>> parts3d;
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
	// true while an effect whose motions have the given name is still playing
	bool isPlaying(const std::string& name) const;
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
	void tornado(Effect& e, glm::vec2 pos);

	// Creates a 3D motion that moves in a straight line while spinning (Parallel of MoveLinear and Spin).
	// The returned pointers are used to start each motion.
	ofxMotion3D& spawn3d(Effect& e, ofxMotion3D::DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor color,
		OFX_MOTION_3D::MoveLinear*& linear, OFX_MOTION_3D::Spin*& spin);
	// Draws dark edges on a box, so the depth is easy to see
	void drawBoxEdges(const ofxMotion3D& m);

	// Variations with the newer motions
	void fountain(Effect& e, glm::vec2 pos);     // Projectile
	void pendulums(Effect& e, glm::vec2 pos);    // Oscillate
	void springs(Effect& e, glm::vec2 pos);      // Spring
	void jelly(Effect& e, glm::vec2 pos);        // Shake + Flash
	void snake(Effect& e, glm::vec2 pos);        // Path + MultiGradation
	void cards(Effect& e, glm::vec2 pos);        // Flip + Blink
	void satellites(Effect& e, glm::vec2 pos);   // Orbit + Pulse
	void rainbowRing(Effect& e, glm::vec2 pos);  // MoveRadial + HueCycle
	void neon(Effect& e, glm::vec2 pos);         // Skew + Flicker

	// An animation variation: its name (set to every motion with setMotionName()) and the function that creates it
	struct Variation {
		std::string name;
		std::function<void(Effect&, glm::vec2)> play;
	};
	std::vector<Variation> variations;
	std::vector<Effect> effects;

	ofxMotion2D background;
	std::vector<ofColor> palette;
	// Colors are picked from the palette in order (not at random).
	// The shapes and the background each go through the palette with their own index.
	size_t paletteIndexColor = 0;
	size_t paletteIndexBackground = 0;
	ofColor bgColorTarget;

	// Keys assigned to the variations, in this order
	const std::string keyOrder = "qwertyuiopasdfghjklzxcvbnm";

	float now = 0.0f, delta = 0.0f, fps = 60.0f;
	const size_t maxEffects = 64;
};
