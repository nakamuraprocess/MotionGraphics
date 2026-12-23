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
		ofColor::aliceBlue,
		ofColor::antiqueWhite,
		ofColor::aqua,
		ofColor::aquamarine,
		ofColor::azure,
		ofColor::beige,
		ofColor::bisque,
		ofColor::black,
		ofColor::blanchedAlmond,
		ofColor::blue,
		ofColor::blueViolet,
		ofColor::brown,
		ofColor::burlyWood,
		ofColor::cadetBlue,
		ofColor::chartreuse,
		ofColor::chocolate,
		ofColor::coral,
		ofColor::cornflowerBlue,
		ofColor::cornsilk,
		ofColor::crimson,
		ofColor::cyan,
		ofColor::darkBlue,
		ofColor::darkCyan,
		ofColor::darkGoldenRod,
		ofColor::darkGreen,
		ofColor::darkGrey,
		ofColor::darkKhaki,
		ofColor::darkMagenta,
		ofColor::darkOliveGreen,
		ofColor::darkOrange,
		ofColor::darkOrchid,
		ofColor::darkRed,
		ofColor::darkSalmon,
		ofColor::darkSeaGreen,
		ofColor::darkSlateBlue,
		ofColor::darkSlateGray,
		ofColor::darkSlateGrey,
		ofColor::darkTurquoise,
		ofColor::darkViolet,
		ofColor::deepPink,
		ofColor::deepSkyBlue,
		ofColor::dodgerBlue,
		ofColor::fireBrick,
		ofColor::floralWhite,
		ofColor::forestGreen,
		ofColor::fuchsia,
		ofColor::gainsboro,
		ofColor::ghostWhite,
		ofColor::gold,
		ofColor::goldenRod,
		ofColor::gray,
		ofColor::green,
		ofColor::greenYellow,
		ofColor::grey,
		ofColor::honeyDew,
		ofColor::hotPink,
		ofColor::indianRed,
		ofColor::indigo,
		ofColor::ivory,
		ofColor::khaki,
		ofColor::lavender,
		ofColor::lavenderBlush,
		ofColor::lawnGreen,
		ofColor::lemonChiffon,
		ofColor::lightBlue,
		ofColor::lightCoral,
		ofColor::lightCyan,
		ofColor::lightGoldenRodYellow,
		ofColor::lightGray,
		ofColor::lightGreen,
		ofColor::lightGrey,
		ofColor::lightPink,
		ofColor::lightSalmon,
		ofColor::lightSeaGreen,
		ofColor::lightSkyBlue,
		ofColor::lightSlateGray,
		ofColor::lightSlateGrey,
		ofColor::lightSteelBlue,
		ofColor::lightYellow,
		ofColor::lime,
		ofColor::limeGreen,
		ofColor::linen,
		ofColor::magenta,
		ofColor::maroon,
		ofColor::mediumAquaMarine,
		ofColor::mediumBlue,
		ofColor::mediumOrchid,
		ofColor::mediumPurple,
		ofColor::mediumSeaGreen,
		ofColor::mediumSlateBlue,
		ofColor::mediumSpringGreen,
		ofColor::mediumTurquoise,
		ofColor::mediumVioletRed,
		ofColor::midnightBlue,
		ofColor::mintCream,
		ofColor::mistyRose,
		ofColor::moccasin,
		ofColor::navajoWhite,
		ofColor::navy,
		ofColor::oldLace,
		ofColor::olive,
		ofColor::oliveDrab,
		ofColor::orange,
		ofColor::orangeRed,
		ofColor::orchid,
		ofColor::paleGoldenRod,
		ofColor::paleGreen,
		ofColor::paleTurquoise,
		ofColor::paleVioletRed,
		ofColor::papayaWhip,
		ofColor::peachPuff,
		ofColor::peru,
		ofColor::pink,
		ofColor::plum,
		ofColor::powderBlue,
		ofColor::purple,
		ofColor::red,
		ofColor::rosyBrown,
		ofColor::royalBlue,
		ofColor::saddleBrown,
		ofColor::salmon,
		ofColor::sandyBrown,
		ofColor::seaGreen,
		ofColor::seaShell,
		ofColor::sienna,
		ofColor::silver,
		ofColor::skyBlue,
		ofColor::slateBlue,
		ofColor::slateGray,
		ofColor::slateGrey,
		ofColor::snow,
		ofColor::springGreen,
		ofColor::steelBlue,
		ofColor::tan,
		ofColor::teal,
		ofColor::thistle,
		ofColor::tomato,
		ofColor::turquoise,
		ofColor::violet,
		ofColor::wheat,
		ofColor::white,
		ofColor::whiteSmoke,
		ofColor::yellow,
		ofColor::yellowGreen,
	};

	// The background color is animated by a ColorGradation motion (it is never drawn itself).
	bgColorTarget = palette[0];
	background.setMotionTransform(std::make_unique<OFX_MOTION_2D::DefaultTransform>());
	background.setMotionColor(std::make_unique<ColorGradation>());
	background.getMotionColor()->setColorSpace(MotionColor::COLOR_SPACE_HSB);
	background.setup(now, DM::RECT, glm::vec2(0, 0), glm::vec2(1.0, 1.0), 1, 1, 0.0f, bgColorTarget, AM::ANCHOR_TOP_LEFT);

	variations = {
		{ "burst", [this](Effect& e, glm::vec2 p) { burst(e, p); } },
		{ "pop", [this](Effect& e, glm::vec2 p) { pop(e, p); } },
		{ "orbit", [this](Effect& e, glm::vec2 p) { orbit(e, p); } },
		{ "train", [this](Effect& e, glm::vec2 p) { train(e, p); } },
		{ "propeller", [this](Effect& e, glm::vec2 p) { propeller(e, p); } },
		{ "bounceRow", [this](Effect& e, glm::vec2 p) { bounceRow(e, p); } },
		{ "confetti", [this](Effect& e, glm::vec2 p) { confetti(e, p); } },
		{ "curves", [this](Effect& e, glm::vec2 p) { curves(e, p); } },
		{ "curtain", [this](Effect& e, glm::vec2 p) { curtain(e, p); } },
		{ "spiral", [this](Effect& e, glm::vec2 p) { spiral(e, p); } },
		{ "rain", [this](Effect& e, glm::vec2 p) { rain(e, p); } },
		{ "fireflies", [this](Effect& e, glm::vec2 p) { fireflies(e, p); } },
		{ "tunnel", [this](Effect& e, glm::vec2 p) { tunnel(e, p); } },
		{ "explode3d", [this](Effect& e, glm::vec2 p) { explode3d(e, p); } },
		{ "ring3d", [this](Effect& e, glm::vec2 p) { ring3d(e, p); } },
		{ "sink", [this](Effect& e, glm::vec2 p) { sink(e, p); } },
		{ "fountain", [this](Effect& e, glm::vec2 p) { fountain(e, p); } },
		{ "pendulums", [this](Effect& e, glm::vec2 p) { pendulums(e, p); } },
		{ "springs", [this](Effect& e, glm::vec2 p) { springs(e, p); } },
		{ "jelly", [this](Effect& e, glm::vec2 p) { jelly(e, p); } },
		{ "snake", [this](Effect& e, glm::vec2 p) { snake(e, p); } },
		{ "cards", [this](Effect& e, glm::vec2 p) { cards(e, p); } },
		{ "satellites", [this](Effect& e, glm::vec2 p) { satellites(e, p); } },
		{ "rainbowRing", [this](Effect& e, glm::vec2 p) { rainbowRing(e, p); } },
		{ "neon", [this](Effect& e, glm::vec2 p) { neon(e, p); } },
		{ "tornado", [this](Effect& e, glm::vec2 p) { tornado(e, p); } }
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
		for (auto& p : e.parts3d) {
			p->update(now);
		}
	}

	// Remove finished parts, then effects with no parts left
	for (auto& e : effects) {
		e.parts.erase(std::remove_if(e.parts.begin(), e.parts.end(),
			[](const std::unique_ptr<ofxMotion2D>& p) { return !p->isAlive(); }), e.parts.end());
		e.parts3d.erase(std::remove_if(e.parts3d.begin(), e.parts3d.end(),
			[](const std::unique_ptr<ofxMotion3D>& p) { return !p->isAlive(); }), e.parts3d.end());
	}
	effects.erase(std::remove_if(effects.begin(), effects.end(),
		[](const Effect& e) { return e.parts.empty() && e.parts3d.empty(); }), effects.end());
}

//--------------------------------------------------------------
void ofApp::draw() {
	ofBackground(background.getMotionColor()->getColor());

	for (auto& e : effects) {
		for (auto& p : e.parts) {
			p->draw();
		}
		if (!e.parts3d.empty()) {
			// oF's default perspective maps the z = 0 plane to screen pixels,
			// so 3D objects can use the click position directly.
			ofEnableDepthTest();
			for (auto& p : e.parts3d) {
				p->draw();
				if (p->getDrawMode() == ofxMotion3D::BOX) {
					drawBoxEdges(*p);
				}
			}
			ofDisableDepthTest();
		}
	}

	ofSetColor(0, 80);
	std::string keys = ofToUpper(keyOrder.substr(0, std::min(keyOrder.size(), variations.size())));
	ofDrawBitmapString("Click or press " + keys + ".  SPACE: change background", 20, ofGetHeight() - 20);
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (key == ' ') {
		changeBackground();
		return;
	}
	// Keys are assigned in keyboard order, one per variation.
	if (key >= 0 && key < 256) {
		size_t index = keyOrder.find((char)std::tolower(key));
		if (index != std::string::npos && index < variations.size()) {
			glm::vec2 pos(ofRandom(ofGetWidth() * 0.2, ofGetWidth() * 0.8), ofRandom(ofGetHeight() * 0.2, ofGetHeight() * 0.8));
			trigger(pos, (int)index);
		}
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

	// curtain covers the whole screen, so it never plays twice at the same time
	if (variations[variation].name == "curtain" && isPlaying("curtain")) {
		return;
	}

	if (effects.size() >= maxEffects) {
		effects.erase(effects.begin());
	}

	effects.emplace_back();
	Effect& effect = effects.back();
	variations[variation].play(effect, pos);

	// Name every motion of the effect after its variation
	for (auto& p : effect.parts) {
		p->setMotionName(variations[variation].name);
	}
	for (auto& p : effect.parts3d) {
		p->setMotionName(variations[variation].name);
	}

	// Occasionally change the background, like Patatap
	if (ofRandom(1.0) < 0.2) {
		changeBackground();
	}
}

//--------------------------------------------------------------
bool ofApp::isPlaying(const std::string& name) const {
	for (const auto& e : effects) {
		for (const auto& p : e.parts) {
			if (p->getMotionName() == name) return true;
		}
		for (const auto& p : e.parts3d) {
			if (p->getMotionName() == name) return true;
		}
	}
	return false;
}

//--------------------------------------------------------------
void ofApp::changeBackground() {
	// Next color in the palette, skipping a color that looks the same as the current background
	// (the palette has pairs with the same value, such as gray and grey)
	ofColor next = bgColorTarget;
	for (size_t i = 0; i < palette.size() && next == bgColorTarget; i++) {
		paletteIndexBackground = (paletteIndexBackground + 1) % palette.size();
		next = palette[paletteIndexBackground];
	}
	bgColorTarget = next;
	background.getMotionColor()->startColorGradation(bgColorTarget, 0.4, ofxeasing::quad::easeOut);
}

//--------------------------------------------------------------
ofColor ofApp::pickColor() {
	// Next color in the palette, skipping the color of the background so the shapes stay visible
	ofColor c = bgColorTarget;
	for (size_t i = 0; i < palette.size() && c == bgColorTarget; i++) {
		c = palette[paletteIndexColor];
		paletteIndexColor = (paletteIndexColor + 1) % palette.size();
	}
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
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLinear>());
		m->setMotionColor(std::make_unique<DefaultColor>());
		m->setup(now, DM::RECT, from, glm::vec2(1.0, 1.0), 40, 40, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveLinear(from, to, 1.0, 0.04 * i, ofxeasing::quart::easeInOut);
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

// A row of circles that bounce like a wave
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
		m->getMotionTransform()->startBounce(glm::vec2(0, -150), 3, 1.4, 0.06 * i);
		fade(*m, 1.2, 0.4);
		e.parts.push_back(std::move(m));
	}
}

// Small rectangles scattering while spinning and shrinking.
// Parallel runs MoveLinear, Rotate and Scale on one object at the same time.
void ofApp::confetti(Effect& e, glm::vec2 pos) {
	const int n = 30;
	for (int i = 0; i < n; i++) {
		auto parallel = std::make_unique<OFX_MOTION_2D::Parallel>();
		auto* linear = parallel->add(std::make_unique<OFX_MOTION_2D::MoveLinear>());
		auto* rotate = parallel->add(std::make_unique<OFX_MOTION_2D::Rotate>());
		auto* scale = parallel->add(std::make_unique<OFX_MOTION_2D::Scale>());

		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::move(parallel));
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::RECT, pos, glm::vec2(1.0, 1.0), 12, 22, 0.0f, pickColor(), AM::ANCHOR_CENTER);

		glm::vec2 distance(ofRandom(-450, 450), ofRandom(-350, 350));
		linear->startMoveLinear(distance, 1.2, 0.0, ofxeasing::quart::easeOut);
		rotate->startRotate(ofRandom(-720, 720), 0.0, 1.2, ofxeasing::quart::easeOut);
		scale->startScale(glm::vec2(-0.8, -0.8), 1.2, 0.0, ofxeasing::quad::easeIn);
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
		m->getMotionTransform()->startMoveCurve(pos, target, ofRandom(-200, 200), 1.0, 0.03 * i, ofxeasing::quad::easeOut);
		fade(*m, 1.0, 0.4);
		e.parts.push_back(std::move(m));
	}
}

// A full-screen color panel sweeping across the screen
// in one of four directions: top to bottom, bottom to top, left to right or right to left
void ofApp::curtain(Effect& e, glm::vec2 pos) {
	float w = ofGetWidth();
	float h = ofGetHeight();
	// Start and end of the top-left corner of the panel, from outside the screen to outside the other side
	const glm::vec2 directions[4][2] = {
		{ glm::vec2(0, -h), glm::vec2(0, h) },   // top to bottom
		{ glm::vec2(0, h), glm::vec2(0, -h) },   // bottom to top
		{ glm::vec2(-w, 0), glm::vec2(w, 0) },   // left to right
		{ glm::vec2(w, 0), glm::vec2(-w, 0) }    // right to left
	};
	int direction = (int)ofRandom(4) % 4;
	glm::vec2 from = directions[direction][0];
	glm::vec2 to = directions[direction][1];
	auto m = std::make_unique<ofxMotion2D>();
	m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLinear>());
	m->setMotionColor(std::make_unique<DefaultColor>());
	m->setup(now, DM::RECT, from, glm::vec2(1.0, 1.0), w, h, 0.0f, pickColor(), AM::ANCHOR_TOP_LEFT);
	m->getMotionTransform()->startMoveLinear(from, to, 0.9, 0.0, ofxeasing::quart::easeInOut);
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
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveLinear>());
		m->setMotionColor(std::make_unique<DefaultColor>());
		m->setup(now, DM::RECT, from, glm::vec2(1.0, 1.0), 4, 80, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveLinear(from, to, 0.8, ofRandom(0.3), ofxeasing::quad::easeIn);
		e.parts.push_back(std::move(m));
	}
}

// Small circles wandering around the click position like fireflies.
// The wandering range grows from 0, so they spread out smoothly from the center.
void ofApp::fireflies(Effect& e, glm::vec2 pos) {
	const int n = 14;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		// The setup position is used as the noise seed, not as the drawing position
		glm::vec2 seed(ofRandom(0, 1000), ofRandom(0, 1000));
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::SineWaveNoise>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::CIRCLE, seed, glm::vec2(1.0, 1.0), 14, 14, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startSineWaveNoise(glm::vec2(0, 0), glm::vec2(220, 220), 0.8, pos, 2.0, 0.0, ofxeasing::quad::easeOut);
		fade(*m, 1.4, 0.6);
		e.parts.push_back(std::move(m));
	}
}

//==============================================================
// 3D variations (ofxMotion3D)
//
// z > 0 comes toward the viewer, z < 0 goes away from the viewer.
//==============================================================

ofxMotion3D& ofApp::spawn3d(Effect& e, ofxMotion3D::DrawMode drawMode, glm::vec3 pos, glm::vec3 size, ofColor color,
	OFX_MOTION_3D::MoveLinear*& linear, OFX_MOTION_3D::Spin*& spin) {
	auto parallel = std::make_unique<OFX_MOTION_3D::Parallel>();
	linear = parallel->add(std::make_unique<OFX_MOTION_3D::MoveLinear>());
	spin = parallel->add(std::make_unique<OFX_MOTION_3D::Spin>());

	auto m = std::make_unique<ofxMotion3D>();
	m->setMotionTransform(std::move(parallel));
	m->setMotionColor(std::make_unique<FadeInFadeOut>());
	m->setup(now, drawMode, pos, size, color);
	e.parts3d.push_back(std::move(m));
	return *e.parts3d.back();
}

void ofApp::drawBoxEdges(const ofxMotion3D& m) {
	int alpha = m.getMotionColor()->getColor().a;
	if (alpha <= 0) {
		return;
	}
	glm::vec3 size = m.getSize() * 1.01f;
	ofPushStyle();
	ofNoFill();
	ofSetColor(0, alpha * 0.35f);
	ofPushMatrix();
	ofMultMatrix(m.getTransformMatrix());
	ofDrawBox(0, 0, 0, size.x, size.y, size.z);
	ofPopMatrix();
	ofPopStyle();
}

// Boxes flying out of the depth toward the viewer
void ofApp::tunnel(Effect& e, glm::vec2 pos) {
	const int n = 14;
	const float radius = 160;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		float radian = TWO_PI / n * i;
		float delay = 0.05f * i;
		glm::vec3 from(pos.x + cos(radian) * radius, pos.y + sin(radian) * radius, -3000);
		glm::vec3 to(from.x, from.y, 400);

		OFX_MOTION_3D::MoveLinear* linear;
		OFX_MOTION_3D::Spin* spin;
		auto& m = spawn3d(e, ofxMotion3D::BOX, from, glm::vec3(50), color, linear, spin);
		linear->startMoveLinear(from, to, 1.2, delay, ofxeasing::quad::easeIn);
		spin->startSpin(glm::vec3(0, 0, 1), 180.0f * (1.2f + delay), 1.2 + delay, 0.0, ofxeasing::linear::easeNone);
		m.getMotionColor()->startFadeInFadeOut(0, 255, 0.0, 1.2 + delay, 0.0, ofxeasing::linear::easeNone);
	}
}

// Boxes, spheres and cones exploding in all 3D directions
void ofApp::explode3d(Effect& e, glm::vec2 pos) {
	const int n = 20;
	const ofxMotion3D::DrawMode shapes[] = { ofxMotion3D::BOX, ofxMotion3D::SPHERE, ofxMotion3D::CONE };
	glm::vec3 from(pos.x, pos.y, 0);
	for (int i = 0; i < n; i++) {
		glm::vec3 distance(ofRandom(-500, 500), ofRandom(-400, 400), ofRandom(-1500, 350));
		glm::vec3 axis(ofRandom(-1, 1), ofRandom(-1, 1), ofRandom(-1, 1));

		OFX_MOTION_3D::MoveLinear* linear;
		OFX_MOTION_3D::Spin* spin;
		auto& m = spawn3d(e, shapes[i % 3], from, glm::vec3(ofRandom(25, 55)), pickColor(), linear, spin);
		linear->startMoveLinear(distance, 1.4, 0.0, ofxeasing::quart::easeOut);
		spin->startSpin(axis + glm::vec3(0.001f), ofRandom(-500, 500), 1.4, 0.0, ofxeasing::linear::easeNone);
		m.getMotionColor()->startFadeInFadeOut(0, 255, 0.0, 1.0, 0.4, ofxeasing::linear::easeNone);
	}
}

// Spheres gathering from the depth into a ring
void ofApp::ring3d(Effect& e, glm::vec2 pos) {
	const int n = 12;
	const float radius = 220;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		float radian = TWO_PI / n * i;
		float delay = 0.05f * i;
		glm::vec3 to(pos.x + cos(radian) * radius, pos.y + sin(radian) * radius, 0);
		glm::vec3 from(to.x, to.y, -2500);

		OFX_MOTION_3D::MoveLinear* linear;
		OFX_MOTION_3D::Spin* spin;
		auto& m = spawn3d(e, ofxMotion3D::SPHERE, from, glm::vec3(44), color, linear, spin);
		linear->startMoveLinear(from, to, 1.0, delay, ofxeasing::back::easeOut);
		m.getMotionColor()->startFadeInFadeOut(0, 255, 0.0, 1.2 + delay, 0.4, ofxeasing::linear::easeNone);
	}
}

// A grid of cubes sinking into the depth, from the center outward
void ofApp::sink(Effect& e, glm::vec2 pos) {
	const int sign = ofSign(ofRandomf());
	const int cols = 5;
	const float spacing = 70;
	ofColor color = pickColor();
	for (int y = 0; y < cols; y++) {
		for (int x = 0; x < cols; x++) {
			glm::vec2 offset((x - (cols - 1) * 0.5f) * spacing, (y - (cols - 1) * 0.5f) * spacing);
			float delay = glm::length(offset) / spacing * 0.08f;
			glm::vec3 from(pos.x + offset.x, pos.y + offset.y, -200);
			glm::vec3 to(from.x, from.y, -2500);

			OFX_MOTION_3D::MoveLinear* linear;
			OFX_MOTION_3D::Spin* spin;
			auto& m = spawn3d(e, ofxMotion3D::BOX, from, glm::vec3(56), color, linear, spin);
			linear->startMoveLinear(from, to, 1.4, delay * 0.5, ofxeasing::quart::easeIn);
			spin->startSpin(glm::vec3(1, 1, 0), sign * 270.0f * (1.4f + delay), 1.6, 0.0, ofxeasing::linear::easeIn);
			m.getMotionColor()->startFadeInFadeOut(0, 255, 0.0, 0.8 + delay * 0.5, 0.6, ofxeasing::linear::easeNone);
		}
	}
}

// Boxes rising in a spiral like a tornado, spinning as they go
void ofApp::tornado(Effect& e, glm::vec2 pos) {
	const int n = 16;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		float delay = 0.05f * i;
		auto parallel = std::make_unique<OFX_MOTION_3D::Parallel>();
		auto* helix = parallel->add(std::make_unique<OFX_MOTION_3D::Helix>());
		auto* spin = parallel->add(std::make_unique<OFX_MOTION_3D::Spin>());
		auto* scale = parallel->add(std::make_unique<OFX_MOTION_3D::Scale>());

		auto m = std::make_unique<ofxMotion3D>();
		m->setMotionTransform(std::move(parallel));
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, ofxMotion3D::BOX, glm::vec3(pos.x, pos.y + 200, 0), glm::vec3(26), color);
		// The helix widens as it rises: Scale grows the boxes, the radius grows with i
		helix->startHelix(glm::vec3(0, -420, 0), 40 + 6 * i, 2.0, 1.6, delay, ofxeasing::sine::easeIn);
		spin->startSpin(glm::vec3(0, 1, 1), 540.0, 1.6, delay, ofxeasing::linear::easeNone);
		scale->startScale(glm::vec3(0.4), glm::vec3(1.4), 1.6, delay, ofxeasing::quad::easeOut);
		m->getMotionColor()->startFadeInFadeOut(0, 255, 0.0, 1.2 + delay, 0.4, ofxeasing::linear::easeNone);
		e.parts3d.push_back(std::move(m));
	}
}

//==============================================================
// Variations with the newer motions
//==============================================================

// Circles shooting up and falling down with gravity
void ofApp::fountain(Effect& e, glm::vec2 pos) {
	const int n = 24;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Projectile>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::CIRCLE, pos, glm::vec2(1.0, 1.0), 14, 14, 0.0f, color, AM::ANCHOR_CENTER);
		glm::vec2 velocity(ofRandom(-250, 250), ofRandom(-750, -450));
		m->getMotionTransform()->startProjectile(velocity, glm::vec2(0, 1400), false, 1.3, ofRandom(0.15));
		fade(*m, 0.9, 0.5);
		e.parts.push_back(std::move(m));
	}
}

// A row of bars swinging like pendulums, slightly out of step
void ofApp::pendulums(Effect& e, glm::vec2 pos) {
	const int n = 7;
	const float spacing = 50;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		glm::vec2 p(pos.x + (i - (n - 1) * 0.5f) * spacing, pos.y);
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Oscillate>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::RECT, p, glm::vec2(1.0, 1.0), 10, 140, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startOscillate(MotionTransform2D::OSCILLATE_ROTATION, glm::vec2(50, 0), glm::vec2(0, 0), 1.2, 2.0, 0.06 * i, ofxeasing::linear::easeNone);
		fade(*m, 1.6, 0.5);
		e.parts.push_back(std::move(m));
	}
}

// Circles jumping out and settling with a spring
void ofApp::springs(Effect& e, glm::vec2 pos) {
	const int n = 10;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		glm::vec2 target = pos + glm::vec2(ofRandom(-250, 250), ofRandom(-200, 200));
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Spring>());
		m->setMotionColor(std::make_unique<FadeInFadeOut>());
		m->setup(now, DM::CIRCLE, pos, glm::vec2(1.0, 1.0), 30, 30, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startSpring(target, 180.0, 8.0, 0.03 * i);
		fade(*m, 1.2, 0.5);
		e.parts.push_back(std::move(m));
	}
}

// A big square that wobbles and flashes white
void ofApp::jelly(Effect& e, glm::vec2 pos) {
	auto m = std::make_unique<ofxMotion2D>();
	m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Shake>());
	m->setMotionColor(std::make_unique<Flash>());
	m->setup(now, DM::RECT, pos, glm::vec2(1.0, 1.0), 180, 180, 0.0f, pickColor(), AM::ANCHOR_CENTER);
	m->getMotionTransform()->startShake(glm::vec2(30, 30), 22.0, 0.9, 0.0, ofxeasing::quad::easeOut);
	m->getMotionColor()->startFlash(ofColor(255), 0.9, 0.0, ofxeasing::quad::easeOut);
	e.parts.push_back(std::move(m));
}

// A chain of rectangles following a random smooth path, changing color on the way
void ofApp::snake(Effect& e, glm::vec2 pos) {
	const int n = 14;
	std::vector<glm::vec2> points = { pos };
	for (int i = 0; i < 4; i++) {
		points.push_back(glm::vec2(ofRandom(ofGetWidth() * 0.1, ofGetWidth() * 0.9), ofRandom(ofGetHeight() * 0.1, ofGetHeight() * 0.9)));
	}
	std::vector<ofColor> colors = { pickColor(), pickColor(), pickColor() };
	for (int i = 0; i < n; i++) {
		float delay = 0.04f * i;
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Path>());
		m->setMotionColor(std::make_unique<MultiGradation>());
		m->setup(now, DM::RECT, pos, glm::vec2(1.0, 1.0), 26, 12, 0.0f, colors[0], AM::ANCHOR_CENTER);
		m->getMotionTransform()->startPath(points, true, true, 1.6, delay, ofxeasing::cubic::easeInOut);
		m->getMotionColor()->setColorSpace(MotionColor::COLOR_SPACE_HSB);
		m->getMotionColor()->startMultiGradation(colors, 1.6, delay, ofxeasing::linear::easeNone);
		e.parts.push_back(std::move(m));
	}
}

// A row of cards flipping over one after another, then blinking out
void ofApp::cards(Effect& e, glm::vec2 pos) {
	const int n = 5;
	const float spacing = 100;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		glm::vec2 p(pos.x + (i - (n - 1) * 0.5f) * spacing, pos.y);
		float delay = 0.08f * i;
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Flip>());
		m->setMotionColor(std::make_unique<Blink>());
		m->setup(now, DM::RECT, p, glm::vec2(1.0, 1.0), 80, 110, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startFlip(true, 0.6, delay, ofxeasing::quad::easeInOut);
		m->getMotionColor()->startBlink(3, 0.6, 0.6 + delay);
		e.parts.push_back(std::move(m));
	}
}

// Circles revolving around the click position, pulsing in white
void ofApp::satellites(Effect& e, glm::vec2 pos) {
	const int n = 6;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		float radius = ofRandom(60, 180);
		float radian = TWO_PI / n * i;
		glm::vec2 start = pos + glm::vec2(cos(radian), sin(radian)) * radius;
		float sweep = (i % 2 == 0) ? 360.0f : -360.0f;
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Orbit>());
		m->setMotionColor(std::make_unique<Pulse>());
		m->setup(now, DM::CIRCLE, start, glm::vec2(1.0, 1.0), 24, 24, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startOrbit(pos, sweep, false, 1.6, 0.0, ofxeasing::cubic::easeInOut);
		m->getMotionColor()->startPulse(ofColor(255), 3.0, 1.6, 0.0, ofxeasing::sine::easeInOut);
		e.parts.push_back(std::move(m));
	}
}

// A ring of circles spreading out while their colors go around the rainbow
void ofApp::rainbowRing(Effect& e, glm::vec2 pos) {
	const int n = 20;
	for (int i = 0; i < n; i++) {
		ofColor color;
		color.setHsb(255.0f / n * i, 200, 255);
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::MoveRadial>());
		m->setMotionColor(std::make_unique<HueCycle>());
		m->setup(now, DM::CIRCLE, pos, glm::vec2(1.0, 1.0), 20, 20, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startMoveRadial(TWO_PI / n * i, glm::vec2(0, 0), glm::vec2(180, 180), 1.2, 0.0, ofxeasing::quart::easeOut);
		m->getMotionColor()->startHueCycle(1.0, 1.2, 0.0, ofxeasing::linear::easeNone);
		e.parts.push_back(std::move(m));
	}
}

// Stacked bars slanting from side to side and flickering like a broken neon sign
void ofApp::neon(Effect& e, glm::vec2 pos) {
	const int n = 5;
	const float spacing = 30;
	ofColor color = pickColor();
	for (int i = 0; i < n; i++) {
		glm::vec2 p(pos.x, pos.y + (i - (n - 1) * 0.5f) * spacing);
		auto m = std::make_unique<ofxMotion2D>();
		m->setMotionTransform(std::make_unique<OFX_MOTION_2D::Skew>());
		m->setMotionColor(std::make_unique<Flicker>());
		m->setup(now, DM::RECT, p, glm::vec2(1.0, 1.0), 260, 16, 0.0f, color, AM::ANCHOR_CENTER);
		m->getMotionTransform()->startSkew(glm::vec2(-30, 0), glm::vec2(30, 0), 1.4, 0.0, ofxeasing::sine::easeInOut);
		m->getMotionColor()->startFlicker(0.9, 14.0, true, 1.4, 0.0);
		e.parts.push_back(std::move(m));
	}
}
