#pragma once
#include "ofMain.h"
#include "TransformObject.h"
#include "Particle.h"  

//TravisNguyen
//CS134
//decided to keep Entity related physics in this file for ease of edit
class Entity : public TransformObject {
public:
    Entity() {
		body.position.set(0, 0, 0);
		body.velocity.set(0, 0, 0);
		body.forces.set(0, 0, 0);
        body.mass = 1.0f;
        body.damping = 0.995f;   
        syncBodyFromTransform();
    }

    virtual void draw() {}

    Particle body;         
    float angVel = 0.0f;   
    float angAccel = 0.0f; 
    float angDamping = 0.995f;

    // apply world-space force
    void applyForce(const ofVec3f& F) { body.forces += F; }

    // thrust along forward
    void applyThrust(float magnitude) {
        glm::vec3 fwd = getForwardDirWorld();
        applyForce(ofVec3f(fwd.x, fwd.y, fwd.z) * magnitude);
    }

    // turn using angular acceleration
    void applyAngularAccel(float aDegPerSec2) { angAccel += aDegPerSec2; }

    // integrate physics once per frame, mainly to get rot accel working
    void updatePhysics() {
        body.integrate();                       
        position = glm::vec3(body.position.x,
            body.position.y,
            body.position.z);

        float dt = ofGetLastFrameTime();
        angVel += angAccel * dt;
        angVel *= angDamping;
        rotation += angVel * dt;
        angAccel = 0.0f;

        wrapToScreen();
    }

    // forward dir in world
    glm::vec3 getForwardDirWorld() const {
        glm::mat4 R = glm::rotate(glm::mat4(1.0f), glm::radians(rotation), glm::vec3(0, 0, -1));
        return glm::vec3(R * glm::vec4(0, -1, 0, 0));
    }

    // helper to fix first frame issue
    void syncBodyFromTransform() { body.position = ofVec3f(position.x, position.y, position.z); }
    void syncTransformFromBody() { position = glm::vec3(body.position.x, body.position.y, body.position.z); }

    int defaultSize = 20;

private:
    void wrapToScreen() {
        float w = ofGetWidth(), h = ofGetHeight();
        ofVec3f p = body.position;
        if (p.x < 0) p.x += w; else if (p.x > w) p.x -= w;
        if (p.y < 0) p.y += h; else if (p.y > h) p.y -= h;
        body.position = p;
        syncTransformFromBody();
    }
};

class Player : public Entity {
public:
    Player() {
        base = 20.0f;
        height = 40.0f;
        radius = 10.0f;
    }

    void draw() override {
        ofPushMatrix();
        ofMultMatrix(getTransform());

        glm::vec3 pTop(0.0f, -height * 0.5f, 0.0f);
        glm::vec3 pLeft(-base * 0.5f, height * 0.5f, 0.0f);
        glm::vec3 pRight(base * 0.5f, height * 0.5f, 0.0f);

		ofNoFill();
        ofSetColor(ofColor::white);
		
        ofDrawTriangle(pTop, pLeft, pRight);


        ofPopMatrix();
    }

private:
    float radius = 10.0f, height = 60.0f, base = 40.0f;
};

class Asteroid : public Entity {
public:
	// size is a scale for the radius; level is used when splitting
	Asteroid(const glm::vec3 & startPos, float size = 40.0f, int level = 0)
		: level(level) {
		position = startPos;
		syncBodyFromTransform();

		body.velocity = ofVec3f(ofRandom(-60, 60), ofRandom(-60, 60), 0);
		angVel = ofRandom(-120, 120); 
		angDamping = 0.998f;
		body.damping = 0.998f;

		// random polygon with >= 10 sides;
		int n = (int)ofRandom(10, 16);
		float baseR = size;
		verticesLocal.clear();
		verticesLocal.reserve(n);

		for (int i = 0; i < n; i++) {
			float t = TWO_PI * (float)i / (float)n;
			float r = baseR * ofRandom(0.65f, 1.0f);
			verticesLocal.emplace_back(r * cosf(t), r * sinf(t), 0.0f);
		}
		//bounding radius once
		boundRadius = 0.0f;
		for (auto & v : verticesLocal) {
			boundRadius = std::max(boundRadius, glm::length(v));
		}
	}

	void draw() override {
		ofPushMatrix();
		ofMultMatrix(getTransform());

		// outline
		ofNoFill();
		ofSetColor(ofColor::white);
		for (int i = 0; i < (int)verticesLocal.size(); i++) {
			const glm::vec3 & a = verticesLocal[i];
			const glm::vec3 & b = verticesLocal[(i + 1) % verticesLocal.size()];
			ofDrawLine(a, b);
		}
		ofFill();

		ofPopMatrix();
	}

	void applyRandomDrift(float mag = 30.0f) {
		body.forces += ofVec3f(ofRandom(-mag, mag), ofRandom(-mag, mag), 0);
	}

	float radius() const { return boundRadius; }
	int getLevel() const { return level; }

	std::vector<Asteroid> split() const {
		std::vector<Asteroid> kids;
		if (level >= 2) return kids; 

		for (int i = 0; i < 4; i++) {
			float childSize = std::max(12.0f, radius() * 0.5f); 
			Asteroid child(position, childSize, level + 1);

			// give them a shove away
			float ang = ofRandom(0, TWO_PI);
			ofVec3f kick(cosf(ang), sinf(ang), 0.0f);
			child.body.position = ofVec3f(position.x, position.y, position.z);
			child.body.velocity = body.velocity + kick * ofRandom(120, 200);
			child.angVel = angVel + ofRandom(-90, 90);
			kids.push_back(child);
		}
		return kids;
	}

private:
	std::vector<glm::vec3> verticesLocal;
	float boundRadius = 20.0f;
	int level = 0; // 0 = big, 1 = medium, 2 = small
};
