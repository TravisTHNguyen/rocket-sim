



#include "ofApp.h"
#include "Util.h"
#include <limits>

//--------------------------------------------------------------
// setup scene, lighting, state and load geometry
//
void ofApp::setup(){
	ofDisableArbTex();
	bWireframe = false;
	bAltKeyDown = false;
	bCtrlKeyDown = false;
	bLanderLoaded = false;
	bTerrainSelected = true;
//	ofSetWindowShape(1024, 768);
	//Setup cameras
	cam.setDistance(10);
	cam.setNearClip(.1);
	cam.setFov(65.5);   // approx equivalent to 28mm in 35mm format

	rocketCam.setNearClip(0.1f);
	rocketCam.setFarClip(5000.0f);
	rocketCam.setFov(65.5f);

	onBoardCam.setNearClip(0.1f);
	onBoardCam.setFarClip(5000.0f);
	onBoardCam.setFov(65.5f);

	zoneCam1.setNearClip(0.1f);
	zoneCam1.setFarClip(5000.0f);
	zoneCam1.setFov(65.5f);
	zoneCam1.setPosition(35.6959, -16, 0.699614);

	zoneCam2.setNearClip(0.1f);
	zoneCam2.setFarClip(5000.0f);
	zoneCam2.setFov(65.5f);
	zoneCam2.setPosition(-37.0994, 22, -37.101);

	zoneCam3.setNearClip(0.1f);
	zoneCam3.setFarClip(5000.0f);
	zoneCam3.setFov(65.5f);
	zoneCam3.setPosition(-58.0997, 6, 59.5052);

	//Setup lights
	ofSetGlobalAmbientColor(ofColor(30, 30, 30));

	light.setup();
	light.setDirectional();
	light.setOrientation(glm::vec3(45, 0, 0));
	light.setDiffuseColor(ofFloatColor(1.2f, 1.2f, 1.2f));
	light.setSpecularColor(ofFloatColor(0.6f, 0.6f, 0.6f));
	light.enable();

	/*
	//White light settings
	bulb1.setAmbientColor(ofFloatColor(0.01, 0.01, 0.01));
	bulb1.setDiffuseColor(ofFloatColor(1, 1, 1));
	bulb1.setSpecularColor(ofFloatColor(1, 1, 1));
	//Yellow light settings
	bulb1.setAmbientColor(ofFloatColor(0.02, 0.02, 0.01));
	bulb1.setDiffuseColor(ofFloatColor(1.0, 0.85, 0.5));
	bulb1.setSpecularColor(ofFloatColor(1.0, 0.85, 0.6));
	//Blue light settings
	bulb1.setAmbientColor(ofFloatColor(0.01, 0.01, 0.03));
	bulb1.setDiffuseColor(ofFloatColor(0.60, 0.70, 1.00));
	bulb1.setSpecularColor(ofFloatColor(0.65, 0.73, 1.00));*/

	zonePos1 = ofVec3f(38.5, -12.25, -4);
	zone1.setup();
	zone1.enable();
	zone1.setSpotlight();
	zone1.setScale(.05);
	zone1.setSpotlightCutOff(30);
	zone1.setAttenuation(1.0, 0.005, 0.0005);
	zone1.setAmbientColor(ofFloatColor(0.01, 0.01, 0.03));
	zone1.setDiffuseColor(ofFloatColor(0.60, 0.70, 1.00));
	zone1.setSpecularColor(ofFloatColor(0.65, 0.73, 1.00));
	zone1.rotate(-40, ofVec3f(1, 0, 0));
	zone1.rotate(137.5, ofVec3f(0, 1, 0));
	zone1.setPosition(zonePos1);

	bulbPos1 = ofVec3f(37.5, -12.9, -3);
	bulb1.setup();
	bulb1.enable();
	bulb1.setSpotlight();
	bulb1.setScale(.015);
	bulb1.setSpotlightCutOff(30);
	bulb1.setAttenuation(1.0, 0.005, 0.0005);
	bulb1.setAmbientColor(ofFloatColor(0.01, 0.01, 0.03));
	bulb1.setDiffuseColor(ofFloatColor(0.60, 0.70, 1.00));
	bulb1.setSpecularColor(ofFloatColor(0.65, 0.73, 1.00));
	bulb1.rotate(40, ofVec3f(1, 0, 0));
	bulb1.rotate(-42.5, ofVec3f(0, 1, 0));
	bulb1.setPosition(bulbPos1);

	zonePos2 = ofVec3f(-45, 26, -38.5);
	zone2.setup();
	zone2.enable();
	zone2.setSpotlight();
	zone2.setScale(.05);
	zone2.setSpotlightCutOff(30);
	zone2.setAttenuation(1.0, 0.005, 0.0005);
	zone2.setAmbientColor(ofFloatColor(0.01, 0.01, 0.03));
	zone2.setDiffuseColor(ofFloatColor(0.60, 0.70, 1.00));
	zone2.setSpecularColor(ofFloatColor(0.65, 0.73, 1.00));
	zone2.rotate(-40, ofVec3f(1, 0, 0));
	zone2.rotate(-110, ofVec3f(0, 1, 0));
	zone2.setPosition(zonePos2);

	bulbPos2 = ofVec3f(-43.75, 25.5, -37.25);
	bulb2.setup();
	bulb2.enable();
	bulb2.setSpotlight();
	bulb2.setScale(.015);
	bulb2.setSpotlightCutOff(30);
	bulb2.setAttenuation(1.0, 0.005, 0.0005);
	bulb2.setAmbientColor(ofFloatColor(0.01, 0.01, 0.03));
	bulb2.setDiffuseColor(ofFloatColor(0.60, 0.70, 1.00));
	bulb2.setSpecularColor(ofFloatColor(0.65, 0.73, 1.00));
	bulb2.rotate(40, ofVec3f(1, 0, 0));
	bulb2.rotate(70, ofVec3f(0, 1, 0));
	bulb2.setPosition(bulbPos2);

	zonePos3 = ofVec3f(-63.5, 9, 63);
	zone3.setup();
	zone3.enable();
	zone3.setSpotlight();
	zone3.setScale(.05);
	zone3.setSpotlightCutOff(30);
	zone3.setAttenuation(1.0, 0.005, 0.0005);
	zone3.setAmbientColor(ofFloatColor(0.01, 0.01, 0.03));
	zone3.setDiffuseColor(ofFloatColor(0.60, 0.70, 1.00));
	zone3.setSpecularColor(ofFloatColor(0.65, 0.73, 1.00));
	zone3.rotate(-40, ofVec3f(1, 0, 0));
	zone3.rotate(-60, ofVec3f(0, 1, 0));
	zone3.setPosition(zonePos3);

	bulbPos3 = ofVec3f(-62, 9, 63.15);
	bulb3.setup();
	bulb3.enable();
	bulb3.setSpotlight();
	bulb3.setScale(.015);
	bulb3.setSpotlightCutOff(30);
	bulb3.setAttenuation(1.0, 0.005, 0.0005);
	bulb3.setAmbientColor(ofFloatColor(0.01, 0.01, 0.03));
	bulb3.setDiffuseColor(ofFloatColor(0.60, 0.70, 1.00));
	bulb3.setSpecularColor(ofFloatColor(0.65, 0.73, 1.00));
	bulb3.rotate(40, ofVec3f(1, 0, 0));
	bulb3.rotate(120, ofVec3f(0, 1, 0));
	bulb3.setPosition(bulbPos3);

	ofSetVerticalSync(true);
	cam.disableMouseInput();
	ofEnableSmoothing();
	ofEnableDepthTest();

	//initLightingAndMaterials();

	mars.loadModel("geo/terrainModel.obj"); //terrainModel.obj moon-houdini.obj");
	mars.setScaleNormalization(false);

	gui.setup();
	gui.add(numLevels.setup("Number of Octree Levels", 1, 1, 10));
	gui.add(bColorLevels.setup("Color Levels", true));
	gui.add(bTimingInfo.setup("Show time to select", false));
	bHide = true;


	float t1 = ofGetElapsedTimeMillis();
	octree.create(mars.getMesh(0), 20);
	float t2 = ofGetElapsedTimeMillis();
	cout << "Number of Verts: " << mars.getMesh(0).getNumVertices() << endl;

	testBox = Box(Vector3(3, 3, 0), Vector3(5, 5, 2));

	levelColors = {
		ofColor::red,
		ofColor::green,
		ofColor::blue,
		ofColor::yellow,
		ofColor::cyan,
		ofColor::magenta,
		ofColor::orange,
		ofColor::purple,
		ofColor::white,
		ofColor::gray
	};

	 bColorOctree = true;

	 landerVel.set(0, 0, 0);
	 landerForces.set(0, 0, 0);
	 gravity.set(0, -1.62f, 0);
	 turbulence = new TurbulenceForce(ofVec3f(10,10,10), ofVec3f(15,15,15));
	 bPhysicsOn = true;

	 thrustUp = thrustDown = thrustLeft = thrustRight = thrustForward = thrustBack = false;
	 landerYawDeg = 0.0f;
	 landerYawVel = 0.0f;
	 rotateLeft = false;
	 rotateRight = false;

	 //Explosion emitter setup
	 explosionEmitter.type = RadialEmitter;
	 explosionEmitter.oneShot = true;
	 explosionEmitter.groupSize = 300;
	 explosionEmitter.particleRadius = 0.3f;
	 explosionEmitter.lifespan = 2.0f;
	 explosionEmitter.rate = 200;
	 explosionEmitter.visible = false;
	 explosionEmitter.radius = 30.0f;

	 explosionImpulse = new ImpulseRadialForce(500.0f);
	 explosionTurb = new TurbulenceForce(ofVec3f(-200, -200, -200), ofVec3f(200, 200, 200));

	 explosionEmitter.sys->addForce(explosionImpulse);
	 explosionEmitter.sys->addForce(explosionTurb);


	 exhaustEmitter.type = ExhaustEmitter;
	 exhaustEmitter.oneShot = false;
	 exhaustEmitter.rate = 200;
	 exhaustEmitter.lifespan = 0.7f;
	 exhaustEmitter.particleRadius = 0.12f;
	 exhaustEmitter.visible = false;
	 exhaustEmitter.velocity = ofVec3f(0, -30, 0);
	 exhaustEmitter.sys->addForce(turbulence);

	 exhaustEmitter.start();
	 initLandingZones();

	     if (lander.loadModel("geo/finalSpacecraftColored.obj")) {
			lander.setScaleNormalization(false);

			ofVec3f startPos(0,50,0);
			lander.setPosition(startPos.x, startPos.y, startPos.z);
			bLanderLoaded = true;

			bboxList.clear();
			for (int i = 0; i < lander.getMeshCount(); i++) {
				bboxList.push_back(Octree::meshBounds(lander.getMesh(i)));
			}

			std::cout << "Auto-loaded lander model with "
				   << lander.getMeshCount() << " meshes.\n";
		} else {
		 std::cout << "Error: Can't load lander model" << endl;
	 }

	 thrustSound.load("sounds/thrust.mp3");
	 thrustSound.setLoop(true);
	 thrustSound.setMultiPlay(false);
	 thrustSound.setVolume(0.7f);

	 explosionSound.load("sounds/explosion.mp3");
	 explosionSound.setLoop(false);
	 explosionSound.setMultiPlay(false);
	 explosionSound.setVolume(0.7f);

	 winSound.load("sounds/win.mp3");
	 winSound.setLoop(false);
	 winSound.setMultiPlay(false);
	 winSound.setVolume(0.7f);

	 zoneSound.load("sounds/zone.mp3");
	 zoneSound.setLoop(false);
	 zoneSound.setMultiPlay(false);
	 zoneSound.setVolume(0.7f);

	 backgroundImage.load("images/star.png");


}

//--------------------------------------------------------------
//
void ofApp::update() {
	float dt = ofGetLastFrameTime();
	if (dt <= 0) return;

	if (bResolvingCollision && bLanderLoaded) {
		glm::vec3 pos = lander.getPosition();
		glm::vec3 step = resolveDir * resolveSpeed * dt;
		pos += step;
		lander.setPosition(pos.x, pos.y, pos.z);

		ofVec3f min = lander.getSceneMin() + lander.getPosition();
		ofVec3f max = lander.getSceneMax() + lander.getPosition();
		Box bounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));

		colBoxList.clear();
		octree.intersect(bounds, octree.root, colBoxList);

		if (!isColliding()) {
			bResolvingCollision = false;
		}
	}

    if (bPhysicsOn && bLanderLoaded) {

		// reset forces
		landerForces.set(0, 0, 0);

		// gravity
		landerForces += gravity * landerMass;
		landerForces += turb;

		if (thrustUp) landerForces += ofVec3f(0, mainThrust, 0);
		if (thrustDown) landerForces += ofVec3f(0, -mainThrust, 0);
		if (thrustLeft) landerForces += ofVec3f(-mainThrust, 0, 0);
		if (thrustRight) landerForces += ofVec3f(mainThrust, 0, 0);
		if (thrustForward) landerForces += ofVec3f(0, 0, -mainThrust);
		if (thrustBack) landerForces += ofVec3f(0, 0, mainThrust);

		if (!outOfFuel) {
			if (thrustUp) landerForces += ofVec3f(0, mainThrust, 0);
			if (thrustDown) landerForces += ofVec3f(0, -mainThrust, 0);
			if (thrustLeft) landerForces += ofVec3f(-mainThrust, 0, 0);
			if (thrustRight) landerForces += ofVec3f(mainThrust, 0, 0);
			if (thrustForward) landerForces += ofVec3f(0, 0, -mainThrust);
			if (thrustBack) landerForces += ofVec3f(0, 0, mainThrust);
		}
		// integrate: v += a*dt; x += v*dt; apply damping
		ofVec3f accel = landerForces / landerMass;
		landerVel += accel * dt;
		landerVel *= landerDamping;


		ofVec3f pos = lander.getPosition();
		pos += landerVel * dt;
		glm::vec3 exhaustLocal(0, -0.3f, 0);
		lander.setPosition(pos.x, pos.y, pos.z);

		float yawTorque = 0.0f;
		float yawRad = glm::radians(landerYawDeg);
		glm::mat4 yawRot = glm::rotate(yawRad, glm::vec3(0, 1, 0));
		glm::vec3 exhaustWorld = glm::vec3(yawRot * glm::vec4(exhaustLocal, 1.0));
		if (rotateLeft) yawTorque += landerYawAccel;
		if (rotateRight) yawTorque -= landerYawAccel;

		    exhaustEmitter.setPosition(
			ofVec3f(pos.x + exhaustWorld.x,
				pos.y + exhaustWorld.y,
				pos.z + exhaustWorld.z)
			);

		landerYawVel += yawTorque * dt;
		landerYawVel *= landerYawDamping;

		landerYawDeg += landerYawVel * dt;

		lander.setRotation(0, landerYawDeg, 0, 1, 0);
		float eyeHeight = 6.0f;
		float noseOffset = 5.0f;
		ofVec3f up (0, 1, 0);
		ofVec3f forwardDir(sin(yawRad), 0, -cos(yawRad));
		forwardDir.normalize();
		ofVec3f eyePos = pos + up * eyeHeight + forwardDir * noseOffset;

		firstPersonCam.setPosition(eyePos);
		firstPersonCam.lookAt(eyePos + forwardDir * 100.0f, up);


	} else if (bLanderLoaded && bExploded) {
		ofVec3f accel = gravity;
		landerVel += accel * dt;
		landerVel *= landerDamping;
		ofVec3f pos = lander.getPosition();
		pos += landerVel * dt;
		lander.setPosition(pos.x, pos.y, pos.z);
	}

	handleTerrainCollision(0.3f); // bounce unless it’s a crash

	updateAltitude();

	explosionEmitter.update();
	exhaustEmitter.update();

	updateFuel(dt);
	updateLandingZoneProgress();
	updateThrustSound();

	if (bLanderLoaded)
	{
		ofVec3f landerPos = lander.getPosition();
		ofVec3f up(0, 1, 0);

		//Update onBoard cam (top-down view)
		float topDownHeight = 40.0f;
		onBoardCam.setPosition(landerPos + (up * topDownHeight));
		onBoardCam.lookAt(landerPos, ofVec3f(0, 0, -1));

		//Update zone cameras
		zoneCam1.lookAt(landerPos, ofVec3f(0, 0, 1));
		zoneCam2.lookAt(landerPos, ofVec3f(0, 0, 1));
		zoneCam3.lookAt(landerPos, ofVec3f(0, 0, 1));

		//Update rocketCam (3rd person view)
		float distBehind = 60.0f;
		float heightAbove = 30.0f;

		//Orient direction be 'forwards'
		float yawRad = glm::radians(landerYawDeg);
		ofVec3f forwardDir(sin(yawRad), 0, -cos(yawRad));
		forwardDir.normalize();
		ofVec3f rocketCamPos = landerPos - (forwardDir * distBehind) + (up * heightAbove);
		rocketCam.setPosition(rocketCamPos);
		rocketCam.lookAt(landerPos, up);
	}
}
//--------------------------------------------------------------
void ofApp::draw() {
	ofBackground(ofColor::black);

	glDepthMask(false);
	if (!bHide) gui.draw();
	glDepthMask(true);

	ofDisableDepthTest();
	if (backgroundImage.isAllocated()) {
		backgroundImage.draw(0, 0, ofGetWidth(), ofGetHeight());
	}

	ofEnableDepthTest();
	if (!bGameStarted) {
		ofPushStyle();

		ofSetColor(0, 0, 0, 180);
		ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

		int cx = ofGetWidth() / 2;
		int cy = ofGetHeight() / 2;

		std::string title = "LUNAR LANDER";
		std::string msg1 = "Fly to all three landing zones";
		std::string msg2 = "Use thrust(Arrow keys, Space (up), L.Shift(down)) and rotation(A,D) to control the lander";
		std::string hint = "Press SPACE to start";

		ofSetColor(255);
		ofDrawBitmapStringHighlight(title,
			cx - 80, cy - 40,
			ofColor::black, ofColor::lightSkyBlue);
		ofDrawBitmapStringHighlight(msg1,
			cx - 150, cy - 10,
			ofColor::black, ofColor::white);
		ofDrawBitmapStringHighlight(msg2,
			cx - 375, cy + 15,
			ofColor::black, ofColor::white);
		ofDrawBitmapStringHighlight(hint,
			cx - 120, cy + 50,
			ofColor::black, ofColor::yellow);

		ofPopStyle();
	}
	//Set the active camera
	ofCamera * activeCam = nullptr;
	if (currentCamMode == 1)
	{
		activeCam = &onBoardCam;
	}
	else if (currentCamMode == 2)
	{
		activeCam = &rocketCam;
	}
	else if (currentCamMode == 3)
	{
		activeCam = &zoneCam1;
	}
	else if (currentCamMode == 4)
	{
		activeCam = &zoneCam2;
	}
	else if (currentCamMode == 5)
	{
		activeCam = &zoneCam3;
	} else if (currentCamMode == 6) {
		activeCam = &firstPersonCam;
	}
	else
	{
		activeCam = &cam;
	}
	activeCam->begin();

	ofPushMatrix();

	if (bWireframe) {
		ofDisableLighting();
		ofSetColor(ofColor::slateGray);
		mars.drawWireframe();
		if (bLanderLoaded) {
			lander.drawWireframe();
			if (!bTerrainSelected) drawAxis(lander.getPosition());
		}
		if (bTerrainSelected) drawAxis(ofVec3f(0, 0, 0));
	}
	else {
		ofEnableLighting();
		mars.drawFaces();
		ofMesh mesh;
		if (bLanderLoaded) {
			lander.drawFaces();
			if (!bTerrainSelected) drawAxis(lander.getPosition());
			if (bDisplayBBoxes) {
				ofNoFill();
				ofSetColor(ofColor::white);
				for (int i = 0; i < lander.getNumMeshes(); i++) {
					ofPushMatrix();
					ofMultMatrix(lander.getModelMatrix());
					ofRotate(-90, 1, 0, 0);
					Octree::drawBox(bboxList[i]);
					ofPopMatrix();
				}
			}

			if (bLanderSelected) {

				ofVec3f min = lander.getSceneMin() + lander.getPosition();
				ofVec3f max = lander.getSceneMax() + lander.getPosition();

				Box bounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));
				ofSetColor(ofColor::white);
				Octree::drawBox(bounds);

				// draw colliding boxes
				//
				ofSetColor(ofColor::lightBlue);
				for (int i = 0; i < colBoxList.size(); i++) {
					Octree::drawBox(colBoxList[i]);
				}
			}
		}
	}
	if (bTerrainSelected) drawAxis(ofVec3f(0, 0, 0));
	// recursively draw octree
	//
	ofDisableLighting();
	int level = 0;
	//	ofNoFill();

	if (bDisplayOctree) {
		ofNoFill();
		octree.draw(
			numLevels,
			0,
			bColorLevels ? &levelColors : nullptr,
			bColorLevels);
	}
	if (bShowLandingZones) {
		ofPushStyle();
		ofDisableDepthTest();
		for (int i = 0; i < landingZones.size(); i++) {
			const auto & lz = landingZones[i];

			glm::vec3 color;
			if (i == 0)
				color = { 0, 255, 0 };
			else if (i == 1)
				color = { 255, 255, 0 };
			else
				color = { 0, 128, 255 };

			ofSetColor(color.x, color.y, color.z, 120);

			ofDrawBox(
				lz.center.x,
				lz.center.y,
				lz.center.z,
				lz.halfSize.x * 2.0f,
				lz.halfSize.y * 1.5f,
				lz.halfSize.z * 2.0f);
		}

		ofEnableDepthTest();
		ofPopStyle();
	}
	explosionEmitter.draw();
	exhaustEmitter.draw();
	ofPopMatrix();

	activeCam->end();
	float ratio = (fuelMax > 0.0f) ? (fuelRemaining / fuelMax) : 0.0f;
	ratio = ofClamp(ratio, 0.0f, 1.0f);

	float barX = 20;
	float barY = 70;
	float barW = 220;
	float barH = 16;

	// background frame


	// text
	ofSetColor(255);
	std::string txt = "Fuel: " + ofToString(fuelRemaining, 1) + " s";
	if (outOfFuel) txt += " (OUT)";
	ofDrawBitmapStringHighlight(txt, barX, barY - 8,
		ofColor::black, ofColor::white);

	ofSetColor(255);
	std::string zonesTxt = "Landing zones visited: " + ofToString(zonesVisitedCount) + "/" + ofToString(landingZones.size());
	ofDrawBitmapStringHighlight(zonesTxt, 20, 40, ofColor::black, ofColor::white);

	if (bShowAltitude) {
		ofSetColor(ofColor::white);
		std::string text = "ALTITUDE: ";

		if (bHasAltitude) {
			// 2 decimal places
			text += ofToString(altitudeAGL, 2) + " m";
			} else {
			text += "N/A";
			}

		int y = 20;
		int x = (ofGetWidth() - 8 * text.size()) / 2;

		ofDrawBitmapStringHighlight(text, x, y, ofColor::black, ofColor::white);
	}
		if (bGameWon) {
		ofPushStyle();

		// semi-transparent dark overlay
		ofSetColor(0, 0, 0, 180);
		ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

		// big success text
		std::string title = "MISSION SUCCESS";
		std::string msg = "You landed in all three zones before running out of fuel!";
		std::string hint = "Press q to restart";

		ofSetColor(255);
		int cx = ofGetWidth() / 2;
		int cy = ofGetHeight() / 2;

		ofDrawBitmapStringHighlight(title,
			cx - 80, cy - 20,
			ofColor::black, ofColor::greenYellow);

		ofDrawBitmapStringHighlight(msg,
			cx - 220, cy + 10,
			ofColor::black, ofColor::white);

		ofDrawBitmapStringHighlight(hint,
			cx - 80, cy + 40,
			ofColor::black, ofColor::white);

		ofPopStyle();
		}

		else if (bGameLost) { // use else-if so win has priority
			ofPushStyle();

			ofSetColor(0, 0, 0, 180);
			ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());

			std::string title = "MISSION FAILED";
			std::string msg = "The lander crashed!";
			std::string hint = "Press q to try again";

			ofSetColor(255);
			int cx = ofGetWidth() / 2;
			int cy = ofGetHeight() / 2;

			ofDrawBitmapStringHighlight(title,
				cx - 80, cy - 20,
				ofColor::black, ofColor::red);
			ofDrawBitmapStringHighlight(msg,
				cx - 140, cy + 10,
				ofColor::black, ofColor::white);
			ofDrawBitmapStringHighlight(hint,
				cx - 80, cy + 40,
				ofColor::black, ofColor::white);

			ofPopStyle();
		}

}


//
//
void ofApp::drawAxis(ofVec3f location) {

	ofPushMatrix();
	ofTranslate(location);

	ofSetLineWidth(1.0);

	// X Axis
	ofSetColor(ofColor(255, 0, 0));
	ofDrawLine(ofPoint(0, 0, 0), ofPoint(1, 0, 0));


	// Y Axis
	ofSetColor(ofColor(0, 255, 0));
	ofDrawLine(ofPoint(0, 0, 0), ofPoint(0, 1, 0));

	// Z Axis
	ofSetColor(ofColor(0, 0, 255));
	ofDrawLine(ofPoint(0, 0, 0), ofPoint(0, 0, 1));

	ofPopMatrix();
}


void ofApp::keyPressed(int key) {
	if (!bGameStarted) {
		if (key == ' ' || key == OF_KEY_RETURN) {
			bGameStarted = true;
		}
		return;
	}
	switch (key) {
	case 'B':
	case 'b':
		bDisplayBBoxes = !bDisplayBBoxes;
		break;
	case 'C':
	case 'c':
		if (cam.getMouseInputEnabled()) cam.disableMouseInput();
		else cam.enableMouseInput();
		break;
	case 'F':
	case 'f':
		ofToggleFullscreen();
		break;
	case 'H':
	case 'h':
		break;
	case 'L':
	case 'l':
		bShowLandingZones = !bShowLandingZones;
		break;
	case 'O':
	case 'o':
		bDisplayOctree = !bDisplayOctree;
		break;
	case 'r':
		cam.reset();
		break;
	case 's':
		savePicture();
		break;
	case 't':
		setCameraTarget();
		break;
	case 'u':
		if (bLanderLoaded && isColliding() && glm::length(lastMoveDir) > 0.0f) {
			resolveDir = -glm::normalize(lastMoveDir);
			bResolvingCollision = true;
		}
		break;
	case 'v':
		togglePointsDisplay();
		break;
	case 'V':
		break;
	case 'w':
		toggleWireframeMode();
		break;
	case OF_KEY_ALT:
		cam.enableMouseInput();
		bAltKeyDown = true;
		break;
	case OF_KEY_CONTROL:
		bCtrlKeyDown = true;
		break;
	case OF_KEY_DEL:
		break;
	default:
		break;
	case OF_KEY_UP:
		if (!outOfFuel) thrustForward = true;
		break;
	case OF_KEY_DOWN:
		if (!outOfFuel) thrustBack = true;
		break;
	case OF_KEY_LEFT:
		if (!outOfFuel) thrustLeft = true;
		break;
	case OF_KEY_RIGHT:
		if (!outOfFuel) thrustRight = true;
		break;
	case ' ':
		if (!outOfFuel) thrustUp = true;
		if (!outOfFuel) exhaustEmitter.start();
		break;
	case OF_KEY_SHIFT:
		if (!outOfFuel) thrustDown = true;
		break;
	case 'p':
	case 'P':
		bPhysicsOn = !bPhysicsOn;
		break;
	case 'G':
	case 'g':
		bShowAltitude = !bShowAltitude;
		break;
	case 'A':
	case 'a':
		rotateLeft = true;
		break;

	case 'd':
	case 'D':
		rotateRight = true;
		break;
	case '0':
		currentCamMode = 0;
		break;
	case '1':
		currentCamMode = 1;
		break;
	case '2':
		currentCamMode = 2;
		break;
	case '3':
		currentCamMode = 3;
		break;
	case '4':
		currentCamMode = 4;
		break;
	case '5':
		currentCamMode = 5;
		break;
	case '6':
		currentCamMode = 6;
		break;
	case 'q':
		fuelRemaining = fuelMax;
		outOfFuel = false;
		bGameWon = false;
		bGameLost = false;

		landingZoneVisited.assign(landingZones.size(), false);
		zonesVisitedCount = 0;

		// maybe reset lander position above first zone
		if (!landingZones.empty()) {
			const auto & lz = landingZones[0];
			lander.setPosition(lz.center.x, lz.center.y + 40.0f, lz.center.z);
		}
		landerVel.set(0, 20, 0);
		landerYawVel = 0.0f;
		bGameStarted = false;
		break;
	}


}

void ofApp::toggleWireframeMode() {
	bWireframe = !bWireframe;
}

void ofApp::toggleSelectTerrain() {
	bTerrainSelected = !bTerrainSelected;
}

void ofApp::togglePointsDisplay() {
	bDisplayPoints = !bDisplayPoints;
}

void ofApp::keyReleased(int key) {

	switch (key) {

	case OF_KEY_ALT:
		cam.disableMouseInput();
		bAltKeyDown = false;
		break;
	case OF_KEY_CONTROL:
		bCtrlKeyDown = false;
		break;
	default:
		break;
	case OF_KEY_UP:
		thrustForward = false;
		break;
	case OF_KEY_DOWN:
		thrustBack = false;
		break;
	case OF_KEY_LEFT:
		thrustLeft = false;
		break;
	case OF_KEY_RIGHT:
		thrustRight = false;
		break;
	case ' ':
		thrustUp = false;
		exhaustEmitter.stop();
		break;
	case OF_KEY_SHIFT:
		thrustDown = false;
		break;
	case 'A':
	case 'a':
		rotateLeft = false;
		break;

	case 'D':
	case 'd':
		rotateRight = false;
		break;
	}
}



//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){


}


//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

	// if moving camera, don't allow mouse interaction
	//
	if (cam.getMouseInputEnabled()) return;

	// if moving camera, don't allow mouse interaction
//
	if (cam.getMouseInputEnabled()) return;

	// if rover is loaded, test for selection
	//
	if (bLanderLoaded) {
		glm::vec3 origin = cam.getPosition();
		glm::vec3 mouseWorld = cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
		glm::vec3 mouseDir = glm::normalize(mouseWorld - origin);

		ofVec3f min = lander.getSceneMin() + lander.getPosition();
		ofVec3f max = lander.getSceneMax() + lander.getPosition();

		Box bounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));
		bool hit = bounds.intersect(Ray(Vector3(origin.x, origin.y, origin.z), Vector3(mouseDir.x, mouseDir.y, mouseDir.z)), 0, 10000);
		if (hit) {
			bLanderSelected = true;
			mouseDownPos = getMousePointOnPlane(lander.getPosition(), cam.getZAxis());
			mouseLastPos = mouseDownPos;
			dragStartPos = lander.getPosition();
			lastMoveDir = glm::vec3(0);
			bInDrag = true;
		}
		else {
			bLanderSelected = false;
		}
	}
	else {
		ofVec3f p;
		raySelectWithOctree(p);
		cout << "Clicked terrain position: "
			 << p.x << ", " << p.y << ", " << p.z << endl;
	}
}

bool ofApp::raySelectWithOctree(ofVec3f &pointRet) {
	ofVec3f mouse(mouseX, mouseY);
	ofVec3f rayPoint = cam.screenToWorld(mouse);
	ofVec3f rayDir = rayPoint - cam.getPosition();
	rayDir.normalize();
	Ray ray = Ray(Vector3(rayPoint.x, rayPoint.y, rayPoint.z),
		Vector3(rayDir.x, rayDir.y, rayDir.z));
	float t1 = ofGetElapsedTimeMicros();
	pointSelected = octree.intersect(ray, octree.root, selectedNode);
	float t2 = ofGetElapsedTimeMicros();

	if (bTimingInfo) {
	   // cout << "Time to Select: " << t2 - t1 << " microsec" << endl;
	}

	if (pointSelected) {
		pointRet = octree.mesh.getVertex(selectedNode.points[0]);
	}
	return pointSelected;
}




//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {

	// if moving camera, don't allow mouse interaction
	//
	if (cam.getMouseInputEnabled()) return;

	if (bInDrag) {

		glm::vec3 landerPos = lander.getPosition();

		glm::vec3 mousePos = getMousePointOnPlane(landerPos, cam.getZAxis());
		glm::vec3 delta = mousePos - mouseLastPos;
		landerPos += delta;
		lander.setPosition(landerPos.x, landerPos.y, landerPos.z);
		mouseLastPos = mousePos;

		lastMoveDir = lander.getPosition() - dragStartPos;

		ofVec3f min = lander.getSceneMin() + lander.getPosition();
		ofVec3f max = lander.getSceneMax() + lander.getPosition();

		Box bounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));

		colBoxList.clear();
		octree.intersect(bounds, octree.root, colBoxList);
	}
	else {
		ofVec3f p;
		raySelectWithOctree(p);
	}
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {
	bInDrag = false;
}



// Set the camera to use the selected point as it's new target
//
void ofApp::setCameraTarget() {

}


//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}



//--------------------------------------------------------------
// setup basic ambient lighting in GL  (for now, enable just 1 light)
//
void ofApp::initLightingAndMaterials() {

	static float ambient[] =
	{ .5f, .5f, .5, 1.0f };
	static float diffuse[] =
	{ 1.0f, 1.0f, 1.0f, 1.0f };

	static float position[] =
	{5.0, 5.0, 5.0, 0.0 };

	static float lmodel_ambient[] =
	{ 1.0f, 1.0f, 1.0f, 1.0f };

	static float lmodel_twoside[] =
	{ GL_TRUE };


	glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT0, GL_POSITION, position);

	glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
	glLightfv(GL_LIGHT1, GL_POSITION, position);


	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, lmodel_ambient);
	glLightModelfv(GL_LIGHT_MODEL_TWO_SIDE, lmodel_twoside);

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
//	glEnable(GL_LIGHT1);
	glShadeModel(GL_SMOOTH);
}

void ofApp::savePicture() {
	ofImage picture;
	picture.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
	picture.save("screenshot.png");
	cout << "picture saved" << endl;
}

//--------------------------------------------------------------
//
// support drag-and-drop of model (.obj) file loading.  when
// model is dropped in viewport, place origin under cursor
//
void ofApp::dragEvent2(ofDragInfo dragInfo) {

	ofVec3f point;
	mouseIntersectPlane(ofVec3f(0, 0, 0), cam.getZAxis(), point);
	if (lander.loadModel(dragInfo.files[0])) {
		lander.setScaleNormalization(false);
//		lander.setScale(.1, .1, .1);
	//	lander.setPosition(point.x, point.y, point.z);
		lander.setPosition(1, 1, 0);

		bLanderLoaded = true;
		for (int i = 0; i < lander.getMeshCount(); i++) {
			bboxList.push_back(Octree::meshBounds(lander.getMesh(i)));
		}

		cout << "Mesh Count: " << lander.getMeshCount() << endl;
	}
	else cout << "Error: Can't load model" << dragInfo.files[0] << endl;
}

bool ofApp::mouseIntersectPlane(ofVec3f planePoint, ofVec3f planeNorm, ofVec3f &point) {
	ofVec2f mouse(mouseX, mouseY);
	ofVec3f rayPoint = cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
	ofVec3f rayDir = rayPoint - cam.getPosition();
	rayDir.normalize();
	return (rayIntersectPlane(rayPoint, rayDir, planePoint, planeNorm, point));
}

//--------------------------------------------------------------
//
// support drag-and-drop of model (.obj) file loading.  when
// model is dropped in viewport, place origin under cursor
//
void ofApp::dragEvent(ofDragInfo dragInfo) {
	if (lander.loadModel(dragInfo.files[0])) {
		bLanderLoaded = true;
		lander.setScaleNormalization(false);
		lander.setPosition(0, 0, 0);
		//cout << "number of meshes: " << lander.getNumMeshes() << endl;
		bboxList.clear();
		for (int i = 0; i < lander.getMeshCount(); i++) {
			bboxList.push_back(Octree::meshBounds(lander.getMesh(i)));
		}

		glm::vec3 origin = cam.getPosition();
		glm::vec3 camAxis = cam.getZAxis();
		glm::vec3 mouseWorld = cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
		glm::vec3 mouseDir = glm::normalize(mouseWorld - origin);
		float distance;

		bool hit = glm::intersectRayPlane(origin, mouseDir, glm::vec3(0, 0, 0), camAxis, distance);
		if (hit) {
			glm::vec3 intersectPoint = origin + distance * mouseDir;

			glm::vec3 min = lander.getSceneMin();
			glm::vec3 max = lander.getSceneMax();
			float offset = (max.y - min.y) / 2.0;
			lander.setPosition(intersectPoint.x, intersectPoint.y - offset, intersectPoint.z);

			landerBounds = Box(Vector3(min.x, min.y, min.z), Vector3(max.x, max.y, max.z));
		}
	}


}

//  intersect the mouse ray with the plane normal to the camera
//  return intersection point.   (package code above into function)
//
glm::vec3 ofApp::getMousePointOnPlane(glm::vec3 planePt, glm::vec3 planeNorm) {
	// Setup our rays
	//
	glm::vec3 origin = cam.getPosition();
	glm::vec3 camAxis = cam.getZAxis();
	glm::vec3 mouseWorld = cam.screenToWorld(glm::vec3(mouseX, mouseY, 0));
	glm::vec3 mouseDir = glm::normalize(mouseWorld - origin);
	float distance;

	bool hit = glm::intersectRayPlane(origin, mouseDir, planePt, planeNorm, distance);

	if (hit) {
		glm::vec3 intersectPoint = origin + distance * mouseDir;

		return intersectPoint;
	}
	else return glm::vec3(0, 0, 0);
}

bool ofApp::isColliding() const {
	return colBoxList.size() >= 10;
}

//helper functions (Travis)
void ofApp::updateAltitude() {
	if (!bShowAltitude || !bLanderLoaded) {
		bHasAltitude = false;
		return;
	}

	// Ray origin = lander position
	glm::vec3 landerPos = lander.getPosition();
	Vector3 origin(landerPos.x, landerPos.y, landerPos.z);
	Vector3 dir(0, -1, 0);

	Ray ray(origin, dir);

	TreeNode hitNode;
	if (!octree.intersect(ray, octree.root, hitNode)) {
		// No octree box hit
		bHasAltitude = false;
		return;
	}

	// Find the closest vertex below the lander inside this leaf node
	float minDist = std::numeric_limits<float>::max();

	// Same mesh used to build the octree
	const ofMesh & mesh = octree.mesh;

	for (int idx : hitNode.points) {
		ofVec3f v = mesh.getVertex(idx);

		if (v.y <= landerPos.y) {
			float dist = landerPos.y - v.y;
			if (dist < minDist) {
				minDist = dist;
			}
		}
	}

	if (minDist < std::numeric_limits<float>::max()) {
		altitudeAGL = minDist; // Altitude above ground level
		bHasAltitude = true;
	} else {
		bHasAltitude = false;
	}
}

void ofApp::handleTerrainCollision(float restitution) {
	if (!bLanderLoaded) return;

	// Build lander bounding box in world space
	ofVec3f min = lander.getSceneMin() + lander.getPosition();
	ofVec3f max = lander.getSceneMax() + lander.getPosition();
	Box bounds = Box(Vector3(min.x, min.y, min.z),
		Vector3(max.x, max.y, max.z));

	// check octree for intersections with terrain
	colBoxList.clear();
	octree.intersect(bounds, octree.root, colBoxList);

	if (colBoxList.empty()) return; // no collision

	ofVec3f normal(0, 1, 0);

	// Normal component of velocity
	float vn = landerVel.dot(normal);

	// If moving into terrain (vn < 0), decide bounce vs crash
	if (vn < 0.0f) {
		float impactSpeed = -vn;

		//Crash condition
		if (impactSpeed > crashSpeedThreshold) {
			triggerExplosion(lander.getPosition(), normal);
			return;
		}

if (!bGameWon && impactSpeed <= safeLandingSpeed && altitudeAGL < 1.0f && isOverLandingZone(lander.getPosition())) {

			onSuccessfulLanding();
			return;
		}


    if (bHasAltitude) {
			glm::vec3 pos = lander.getPosition();

			float groundY = pos.y - altitudeAGL;
			// recalc bounding box bottom in case it changed
			ofVec3f min = lander.getSceneMin() + lander.getPosition();
			float bottomY = min.y;

			float penetration = groundY - bottomY;
			if (penetration > 0.0f) {
				pos.y += penetration + 0.01f;
				lander.setPosition(pos.x, pos.y, pos.z);
			}
		}

		// Bounce: split velocity into normal & tangential components
		ofVec3f vN = normal * vn;
		ofVec3f vT = landerVel - vN;

		ofVec3f vN_after = -restitution * vN; // reflect + scale
		landerVel = vT + vN_after;

		//damping on contact
		landerVel *= 0.98f;
	}
}

void ofApp::triggerExplosion(const glm::vec3 & pos, const ofVec3f & collisionNormal) {

	bExploded = true;

	std::cout << "LANDER CRASHED!" << std::endl;
	thrustSound.stop();
	explosionSound.stop(); // ensure restart from beginning
	explosionSound.play();
	//catapult the ship away
	ofVec3f randomDir = collisionNormal + ofVec3f(ofRandom(-0.6f, 0.6f), ofRandom(0.0f, 0.6f), ofRandom(-0.6f, 0.6f));
	randomDir.normalize();
	landerVel = randomDir * 80.0f;
	landerYawVel = ofRandom(-360.0f, 360.0f);

	// Start explosion emitter at crash position
	explosionEmitter.setPosition(ofVec3f(pos.x, pos.y, pos.z));
	explosionEmitter.sys->reset();
	explosionEmitter.start();

	    if (!bGameWon) {
		bGameLost = true;
	}
}

void ofApp::initLandingZones() {
	landingZones.clear();

	// Terrain bounds
	ofVec3f tmin = mars.getSceneMin();
	ofVec3f tmax = mars.getSceneMax();

	float midZ = (tmin.z + tmax.z) * 0.5f;

	// ---- Easy-to-move landing cubes ----
	float x1 = ofLerp(tmin.x, tmax.x, 0.25f);
	float x2 = ofLerp(tmin.x, tmax.x, 0.50f);
	float x3 = ofLerp(tmin.x, tmax.x, 0.75f);

	float cubeSize = 10.0f; // full width of cube in X and Z

	LandingZone z1, z2, z3;
	z1.center = glm::vec3(35.6959, -16.7598, 0.699614);
	z2.center = glm::vec3(-35.6984, 21.9304, -37.1026);
	z3.center = glm::vec3(-58.0996f, 5.01138f, 58.1072f);

	z1.halfSize = glm::vec3(cubeSize * 0.5f, 3.0f, cubeSize * 0.5f);
	z2.halfSize = glm::vec3(cubeSize * 0.5f, 3.0f, cubeSize * 0.5f);
	z3.halfSize = glm::vec3(cubeSize * 0.5f, 3.0f, cubeSize * 0.5f);

	landingZones = { z1, z2, z3 };

	for (auto & lz : landingZones) {
		Ray ray(Vector3(lz.center.x, 5000, lz.center.z), Vector3(0, -1, 0));
		TreeNode hit;
		if (!octree.intersect(ray, octree.root, hit)) continue;

		float maxY = -9999999;
		const ofMesh & mesh = octree.mesh;

		for (int idx : hit.points) {
			ofVec3f v = mesh.getVertex(idx);
			// search near footprint of cube
			if (fabs(v.x - lz.center.x) < lz.halfSize.x && fabs(v.z - lz.center.z) < lz.halfSize.z) {

				if (v.y > maxY) maxY = v.y;
			}
		}

		if (maxY > -9999999) {
			lz.center.y = maxY + lz.halfSize.y; // place cube ON the terrain
		}
	}
	landingZoneVisited.assign(landingZones.size(), false);
	zonesVisitedCount = 0;
}

bool ofApp::isOverLandingZone(const glm::vec3 & pos) const {
	for (const auto & lz : landingZones) {
		bool insideX = fabs(pos.x - lz.center.x) <= lz.halfSize.x;
		bool insideZ = fabs(pos.z - lz.center.z) <= lz.halfSize.z;
		bool insideY = fabs(pos.y - lz.center.y) <= lz.halfSize.y;

		// We only care about horizontal footprint + being close to surface
		if (insideX && insideZ)
			return true;
	}
	return false;
}

void ofApp::onSuccessfulLanding() {
	//std::cout << "LANDED IN A CUBE ZONE !" << std::endl;
	landerVel.set(0, 0, 0);
}

void ofApp::updateFuel(float dt) {
	if (!bLanderLoaded || outOfFuel) return;

	// Thrusters that should burn fuel
	bool thrustersOn = thrustUp || thrustDown || thrustLeft || thrustRight || thrustForward || thrustBack || rotateLeft || rotateRight; // if you want rotation to cost fuel

	if (!thrustersOn) return;

	fuelRemaining -= dt;
	if (fuelRemaining <= 0.0f) {
		fuelRemaining = 0.0f;
		outOfFuel = true;

		std::cout << "OUT OF FUEL!\n";

		// Optional: clear thrust flags
		thrustUp = thrustDown = thrustLeft = thrustRight = thrustForward = thrustBack = false;
		rotateLeft = rotateRight = false;
	}
}

void ofApp::updateLandingZoneProgress() {
	if (!bLanderLoaded || landingZones.empty()) return;

	glm::vec3 pos = lander.getPosition();

	for (size_t i = 0; i < landingZones.size(); ++i) {
		if (landingZoneVisited[i]) continue;

		const auto & lz = landingZones[i];

		bool insideX = fabs(pos.x - lz.center.x) <= lz.halfSize.x;
		bool insideY = fabs(pos.y - lz.center.y) <= lz.halfSize.y;
		bool insideZ = fabs(pos.z - lz.center.z) <= lz.halfSize.z;

		if (insideX && insideY && insideZ) {
			landingZoneVisited[i] = true;
			zonesVisitedCount++;
			zoneSound.stop(); // restart from beginning
			zoneSound.play();
		}
	}

	if (!bGameWon && allLandingZonesVisited() && !outOfFuel) {
		bGameWon = true;
		std::cout << "All landing zones visited before fuel ran out! YOU WIN.\n";

		// freeze motion a bit
		landerVel.set(0, 0, 0);
		landerYawVel = 0.0f;
		// optional: bPhysicsOn = false;
		thrustSound.stop();
		winSound.stop();
		winSound.play();
	}
}

bool ofApp::allLandingZonesVisited() const {
	if (landingZones.empty()) return false;
	for (bool v : landingZoneVisited) {
		if (!v) return false;
	}
	return true;
}

void ofApp::updateThrustSound() {
	bool thrustersOn = (thrustUp || thrustDown || thrustLeft || thrustRight || thrustForward || thrustBack || rotateLeft || rotateRight) && !outOfFuel;

	if (thrustersOn) {
		if (!thrustSound.isPlaying()) {
			thrustSound.play();
		}
	} else {
		if (thrustSound.isPlaying()) {
			thrustSound.stop();
		}
	}
}
