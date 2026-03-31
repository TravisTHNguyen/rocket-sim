#pragma once

#include "ofMain.h"
#include "ofxGui.h"
#include  "ofxAssimpModelLoader.h"
#include "Octree.h"
#include <glm/gtx/intersect.hpp>
#include "ParticleEmitter.h"
#include "ParticleSystem.h"


class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent2(ofDragInfo dragInfo);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);
		void drawAxis(ofVec3f);
		void initLightingAndMaterials();
		void savePicture();
		void toggleWireframeMode();
		void togglePointsDisplay();
		void toggleSelectTerrain();
		void setCameraTarget();
		bool mouseIntersectPlane(ofVec3f planePoint, ofVec3f planeNorm, ofVec3f &point);
		bool raySelectWithOctree(ofVec3f &pointRet);
		glm::vec3 getMousePointOnPlane(glm::vec3 p , glm::vec3 n);

		ofxAssimpModelLoader mars, lander, moon;
		ofLight light;
		Box boundingBox, landerBounds;
		Box testBox;
		vector<Box> colBoxList;
		bool bLanderSelected = false;
		Octree octree;
		TreeNode selectedNode;
		glm::vec3 mouseDownPos, mouseLastPos;
		bool bInDrag = false;
		//Saul
		//Initialize cams
		ofEasyCam cam;
		ofCamera rocketCam;
		ofCamera onBoardCam;
		ofCamera zoneCam1;
		ofCamera zoneCam2;
		ofCamera zoneCam3;
		ofCamera firstPersonCam;
		int currentCamMode = 0;
		//Saul
		//Intialize landing zone floodlights
		ofVec3f zonePos1;
		ofLight zone1;
		ofVec3f zonePos2;
		ofLight zone2;
		ofVec3f zonePos3;
		ofLight zone3;
		ofVec3f bulbPos1;
		ofLight bulb1;
		ofVec3f bulbPos2;
		ofLight bulb2;
		ofVec3f bulbPos3;
		ofLight bulb3;

		ofxIntSlider numLevels;
		ofxPanel gui;

		bool bAltKeyDown;
		bool bCtrlKeyDown;
		bool bWireframe;
		bool bDisplayPoints;
		bool bPointSelected;
		bool bHide;
		bool pointSelected = false;
		bool bDisplayLeafNodes = false;
		bool bDisplayOctree = false;
		bool bDisplayBBoxes = false;

		bool bLanderLoaded;
		bool bTerrainSelected;

		ofVec3f selectedPoint;
		ofVec3f intersectPoint;

		vector<Box> bboxList;

		const float selectionRange = 4.0;

		vector<ofColor> levelColors;
		ofxToggle bColorOctree;
		ofxToggle bColorLevels;
		ofxToggle bTimingInfo;

		bool isColliding() const;
		bool bResolvingCollision = false;
		glm::vec3 dragStartPos = glm::vec3(0);
		glm::vec3 lastMoveDir = glm::vec3(0);
		glm::vec3 resolveDir = glm::vec3(0);
		float resolveSpeed = 50.0f;

		//Travis Nguyen (Physics, Collision, Game States)
		bool bPhysicsOn = true;

		ofVec3f landerVel = ofVec3f(0, 0, 0);
		ofVec3f landerForces = ofVec3f(0, 0, 0);
		float landerMass = 1.0f;
		float landerDamping = 0.995f;

		// non Earth gravity
		ofVec3f gravity = ofVec3f(0, -1.62f, 0);

		// Thruster input flags
		bool thrustUp = false;
		bool thrustDown = false;
		bool thrustLeft = false;
		bool thrustRight = false;
		bool thrustForward = false;
		bool thrustBack = false;

		float landerYawDeg = 0.0f;
		float landerYawVel = 0.0f;
		float landerYawAccel = 300.0f;
		float landerYawDamping = 0.99f;

		bool rotateLeft = false;
		bool rotateRight = false;

		float mainThrust = 30.0f;

		bool bShowAltitude = true;
		bool bHasAltitude = false;
		float altitudeAGL = 0.0f;

		void updateAltitude();

		bool bExploded = false;
		float crashSpeedThreshold = 10.0f; //speed that counts as a crash

		ParticleEmitter explosionEmitter;
		ParticleSystem landerSys;
		ImpulseRadialForce * explosionImpulse = nullptr;
		TurbulenceForce * explosionTurb = nullptr;
		TurbulenceForce *turbulence;
		ofVec3f turb = ofVec3f(
			ofRandom(-2,2),
			ofRandom(-1,1),
			ofRandom(-2,2));
		void handleTerrainCollision(float restitution = 0.3f);
		void triggerExplosion(const glm::vec3 & pos, const ofVec3f & collisionNormal);

		float terrainScale = 5.0f;

		ParticleEmitter exhaustEmitter;

		struct LandingZone {
			glm::vec3 center;
			glm::vec3 halfSize;
		};

		vector<LandingZone> landingZones;
		bool bShowLandingZones = true;
		bool bGameWon = false;
		float safeLandingSpeed = 15.0f;
		void initLandingZones();
		bool isOverLandingZone(const glm::vec3 & pos) const;
		void onSuccessfulLanding();

		float fuelMax = 60.0f;
		float fuelRemaining = 45.0f;
		bool outOfFuel = false;
		void updateFuel(float dt);
		std::vector<bool> landingZoneVisited;
		int zonesVisitedCount = 0;
		void updateLandingZoneProgress();
		bool allLandingZonesVisited() const;

		ofSoundPlayer thrustSound;
		ofSoundPlayer explosionSound;
		ofSoundPlayer winSound;
		ofSoundPlayer zoneSound;
		void updateThrustSound();

		ofImage backgroundImage;
		bool bGameLost = false;
		bool bGameStarted = false;
};
