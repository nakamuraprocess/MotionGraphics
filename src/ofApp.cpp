#include "ofApp.h"

using DM = ofxMotion2D::DrawMode;
using AM = ofxMotion2D::AnchorMode;

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetFrameRate((int)fps);
	ofSetVerticalSync(true);
	delta = 1.0f / fps;
	ofSetCircleResolution(64);
	ofEnableAlphaBlending();

	palette = {
		ofColor(181, 181, 181), // grey
		ofColor(40, 40, 40),    // black
		ofColor(255, 107, 107), // red
		ofColor(255, 204, 92),  // yellow
		ofColor(80, 200, 170),  // teal
		ofColor(84, 160, 255),  // blue
		ofColor(170, 120, 230), // purple
		ofColor(250, 250, 245)  // white
	};

	// The background color is animated by a ColorGradation motion (it is never drawn itself).
	bgColorTarget = palette[0];
	background.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	background.setMotionColor(std::make_unique<ColorGradation>());
	background.setup(now, DM::RECT, glm::vec2(0, 0), glm::vec2(1.0, 1.0), 1, 1, 0.0f, bgColorTarget, AM::ANCHOR_TOP_LEFT);

	variations = {
		[this](Effect& e, glm::vec2 p) { burst(e, p); },
		[this](Effect& e, glm::vec2 p) { pop(e, p); },
		[this](Effect& e, glm::vec2 p) { orbit(e, p); },
		[this](Effect& e, glm::vec2 p) { train(e, p); },
		[this](Effect& e, glm::vec2 p) { propeller(e, p); },
		[this](Effect& e, glm::vec2 p) { bounceRow(e, p); },
		[this](Effect& e, glm::vec2 p) { confetti(e, p); },
		[this](Effect& e, glm::vec2 p) { curves(e, p); },
		[this](Effect& e, glm::vec2 p) { curtain(e, p); },
		[this](Effect& e, glm::vec2 p) { spiral(e, p); },
		[this](Effect& e, glm::vec2 p) { rain(e, p); }
	};
}

//--------------------------------------------------------------
void ofApp::update() {
	now += delta;

	background.update(now);
	for (auto& e : effects) {
		for (auto& p : e.parts) {
			p->update(now);
		}
	}

	// Remove finished effects
	effects.erase(std::remove_if(effects.begin(), effects.end(),
		[](const Effect& e) { return !e.isAlive(); }), effects.end());
}

//--------------------------------------------------------------
void ofApp::draw() {
	ofBackground(background.getMotionColor()->getColor());

	for (auto& e : effects) {
		for (auto& p : e.parts) {
			p->draw();
		}
	}

	ofSetColor(0, 80);
	ofDrawBitmapString("Click or press A-Z / 0-9.  SPACE: change background", 20, ofGetHeight() - 20);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (key == ' ') {
		changeBackground();
		return;
	}
	if ((key >= 'a' && key <= 'z') || (key >= 'A' && key <= 'Z') || (key >= '0' && key <= '9')) {
		// Each key always plays the same variation, like Patatap.
		int variation = std::tolower(key) % variations.size();
		glm::vec2 pos(ofRandom(ofGetWidth() * 0.2, ofGetWidth() * 0.8), ofRandom(ofGetHeight() * 0.2, ofGetHeight() * 0.8));
		trigger(pos, variation);
	}
}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {
	trigger(glm::vec2(x, y));
}

//--------------------------------------------------------------
void ofApp::trigger(glm::vec2 pos, int variation) {
	if (variation < 0) {
		variation = (int)ofRandom(variations.size());
	}

	if (effects.size() >= maxEffects) {
		effects.erase(effects.begin());
	}

	effects.emplace_back();
	variations[variation](effects.back(), pos);

	// Occasionally change the background, like Patatap
	if (ofRandom(1.0) < 0.2) {
		changeBackground();
	}
}

//--------------------------------------------------------------
void ofApp::changeBackground() {
	ofColor next;
	do {
		next = palette[(int)ofRandom(palette.size())];
	} while (next == bgColorTarget);
	bgColorTarget = next;
	background.getMotionColor()->startColorGradation(bgColorTarget, 0.4, ofxeasing::quad::easeOut);
}

//--------------------------------------------------------------
ofColor ofApp::pickColor() {
	ofColor c;
	do {
		c = palette[(int)ofRandom(palette.size())];
	} while (c == bgColorTarget);
	return c;
}

//--------------------------------------------------------------
void ofApp::fade(ofxMotion2D& m, float hold, float out) {
	m.getMotionColor()->startFadeInFadeOut(0, 255, 0.0, hold, out, ofxeasing::linear::easeNone);
}

//==============================================================
// Variations
//
// Each motion is created in the following steps:
//   1. Create an ofxMotion2D
//   2. Set the transform motion and the color motion
//   3. setup() with the current time "now"
//   4. Start the animations (start*() can be called right after setup())
//   5. Add it to the effect
//==============================================================

// Circles flying outward in all directions
void ofApp::burst(Effect& e, glm::vec2 pos) {
	const int n = 16;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveRadial>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::CIRCLE, pos, glm::vec2(1.0, 1.0), 18, 18, 0.0f, color, AM::ANCHOR_CENTER);
		float radian = TWO_PI / n * i;
		m->getMotionTransform()->startMoveRadial(radian, glm::vec2(0, 0), glm::vec2(220, 220), 0.8, 0.0, ofxeasing::quart::easeOut);
		fade(*m, 0.4, 0.5);
		e.parts.push_back(std::move(m));
	}
}

// A circle that pops up and fades away
void ofApp::pop(Effect& e, glm::vec2 pos) {
	auto m = std::make_unique<ofxMotion2D>();
	m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Scale>());
	m->setMotionColor(std::make_unique<FadeInFadeOut>());
	m->setup(now, DM::CIRCLE, pos, glm::vec2(1.0, 1.0), 60, 60, 0.0f, pickColor(), AM::ANCHOR_CENTER);
	m->getMotionTransform()->startScale(glm::vec2(0.2, 0.2), glm::vec2(8.0, 8.0), 0.7, 0.0, ofxeasing::exp::easeOut);
	fade(*m, 0.2, 0.5);
	e.parts.push_back(std::move(m));
}

// Triangles orbiting around the click position
void ofApp::orbit(Effect& e, glm::vec2 pos) {
	const int n = 8;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveCircle>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::TRIANGLE, pos, glm::vec2(1.0, 1.0), 30, 30, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveCircle(TWO_PI / n * i, glm::vec2(140, 140), 1.2, 0.05 * i, ofxeasing::cubic::easeInOut);
		fade(*m, 1.0, 0.6);
		e.parts.push_back(std::move(m));
	}
}

// A row of squares running across the screen
void ofApp::train(Effect& e, glm::vec2 pos) {
	const int n = 12;
	ofColor color = pickColor();
	bool toRight = ofRandom(1.0) < 0.5;
	glm::vec2 from(toRight ? -50 : ofGetWidth() + 50, pos.y);
	glm::vec2 to(toRight ? ofGetWidth() + 50 : -50, pos.y);
	for (int i = 0; i < n; i++) {
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLiner>());
		m->setMotionColor(std::make_unique<DefaultColor>());
		m->setup(now, DM::RECT, from, glm::vec2(1.0, 1.0), 40, 40, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveLiner(from, to, 1.0, 0.04 * i, ofxeasing::quart::easeInOut);
		e.parts.push_back(std::move(m));
	}
}

// Bars spinning like a propeller
void ofApp::propeller(Effect& e, glm::vec2 pos) {
	const int n = 3;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		float start = 180.0f / n * i + 0.01f;
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Rotate>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::RECT, pos, glm::vec2(1.0, 1.0), 320, 14, start, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startRotate(start, start + 360.0f, 0.0, 1.2, ofxeasing::quart::easeInOut);
		fade(*m, 0.9, 0.4);
		e.parts.push_back(std::move(m));
	}
}

// A row of circles that bounce
void ofApp::bounceRow(Effect& e, glm::vec2 pos) {
	const int n = 7;
	const float spacing = 60;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		glm::vec2 p(pos.x + (i - (n - 1) * 0.5f) * spacing, pos.y);
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Bounce>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::CIRCLE, p, glm::vec2(1.0, 1.0), 40, 40, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startBounce();
		fade(*m, 0.4, 0.4);
		e.parts.push_back(std::move(m));
	}
}

// Small rectangles scattering while spinning and shrinking
void ofApp::confetti(Effect& e, glm::vec2 pos) {
	const int n = 30;
	for (int i = 0; i < n; i++) {
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLinerRotateScale>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		// A non-zero initial angle enables rotation drawing
		m->setup(now, DM::RECT, pos, glm::vec2(1.0, 1.0), 12, 22, 0.01f, pickColor(), AM::ANCHOR_CENTER);
		auto* t = m->getMotionTransform();
		glm::vec2 distance(ofRandom(-450, 450), ofRandom(-350, 350));
		t->startMoveLiner(distance, 1.2, 0.0, ofxeasing::quart::easeOut);
		t->startRotate(ofRandom(-720, 720), 0.0, 1.2, ofxeasing::quart::easeOut);
		t->startScale(glm::vec2(-0.8, -0.8), 1.2, 0.0, ofxeasing::quad::easeIn);
		fade(*m, 0.9, 0.4);
		e.parts.push_back(std::move(m));
	}
}

// Circles flying to random points along curves
void ofApp::curves(Effect& e, glm::vec2 pos) {
	const int n = 10;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		glm::vec2 target(ofRandom(ofGetWidth()), ofRandom(ofGetHeight()));
		if (glm::distance(target, pos) < 1.0f) {
			target.x += 100;
		}
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveCurve>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::CIRCLE, pos, glm::vec2(1.0, 1.0), 22, 22, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveCurve(pos, target, ofRandom(-200, 200), 1.0, 0.03 * i, ofxeasing::cubic::easeInOut);
		fade(*m, 1.0, 0.4);
		e.parts.push_back(std::move(m));
	}
}

// A full-screen color panel sweeping across the screen
void ofApp::curtain(Effect& e, glm::vec2 pos) {
	float w = ofGetWidth();
	float h = ofGetHeight();
	bool vertical = ofRandom(1.0) < 0.5;
	glm::vec2 from = vertical ? glm::vec2(0, -h) : glm::vec2(-w, 0);
	glm::vec2 to = vertical ? glm::vec2(0, h) : glm::vec2(w, 0);
	auto m = std::make_unique<ofxMotion2D>();
	m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLiner>());
	m->setMotionColor(std::make_unique<DefaultColor>());
	m->setup(now, DM::RECT, from, glm::vec2(1.0, 1.0), w, h, 0.0f, pickColor(), AM::ANCHOR_TOP_LEFT);
	m->getMotionTransform()->startMoveLiner(from, to, 0.9, 0.0, ofxeasing::quart::easeInOut);
	e.parts.push_back(std::move(m));
}

// Circles appearing one after another along a spiral
void ofApp::spiral(Effect& e, glm::vec2 pos) {
	const int n = 24;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		float radius = 20 + i * 12;
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveRadial>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::CIRCLE, pos, glm::vec2(1.0, 1.0), 16, 16, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveRadial(i * 0.5f, glm::vec2(0, 0), glm::vec2(radius, radius), 0.6, 0.02 * i, ofxeasing::back::easeOut);
		fade(*m, 0.9, 0.4);
		e.parts.push_back(std::move(m));
	}
}

// Thin lines falling from the top
void ofApp::rain(Effect& e, glm::vec2 pos) {
	const int n = 12;
	ofColor color = pickColor();
	float h = ofGetHeight();
	for (int i = 0; i < n; i++) {
		glm::vec2 from(pos.x + ofRandom(-300, 300), -100);
		glm::vec2 to(from.x, h + 100);
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLiner>());
		m->setMotionColor(std::make_unique<DefaultColor>());
		m->setup(now, DM::RECT, from, glm::vec2(1.0, 1.0), 4, 80, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveLiner(from, to, 0.8, ofRandom(0.3), ofxeasing::quad::easeIn);
		e.parts.push_back(std::move(m));
	}
}
