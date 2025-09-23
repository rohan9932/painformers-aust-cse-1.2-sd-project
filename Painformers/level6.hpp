#ifndef LEVEL6_H
#define LEVEL6_H
#include "utility.hpp"
#include "character.hpp"
#include "traps.hpp"
#include "menu.hpp"
#include <iostream>
using namespace std;

//==================================Variables=============================//

//trap class
Spike spikeLvl6[2];
Spike rotatedSpikeLvl6;
Portal portalLvl6;
Portal newPortalLvl6;
Portal destPortalLvl6;
Bouncer bouncerLvl6;
Bouncer bouncerLvl6Up;

bool isPortalLvl6Spawned;
bool isNewPortalLvl6Spawned;
bool isLvl6SpikeDeployed[4];
bool isLvl6WellDeployed[2];
bool isBouncerLvl6Triggered;

//Map Boundaries
int lvl6mapBoundaryLeft;
int lvl6mapBoundaryRight;
int lvl6mapBoundaryBottom;
int lvl6mapBoundarytop;
//CheckPoint Images
int cpImageLvl6[2];

//trap variables
int newWidth;
int wellHeight6;
int wellwidth6;
int wellBoundary;

//==============================Resource load==============================//

void loadLvl6() {
	for (int i = 0; i < 4; i++) {
		spikeLvl6[i].loadSpike();
	}
	rotatedSpikeLvl6.loadSpike(1);
	bouncerLvl6.loadBouncer();
	bouncerLvl6Up.loadBouncer(1);
	//CheckPoint Images initialize
	cpImageLvl6[0] = iLoadImage("Images/currentPage/cpMessageLvl6_top.jpg");
	cpImageLvl6[1] = iLoadImage("Images/currentPage/cpMessageLvl6_bottom.jpg");
	//loading portal
	portalLvl6.loadPortal();
	newPortalLvl6.loadPortal();
	destPortalLvl6.loadPortal();
}




//=============================Initialize=================================//

void lvl6Initialize() {
	lvl6mapBoundaryLeft = 250;
	lvl6mapBoundaryRight = 980;
	lvl6mapBoundaryBottom = 200;
	lvl6mapBoundarytop = 520;
	Player.x = lvl6mapBoundaryLeft + 50;
	Player.y = lvl6mapBoundaryBottom;
	spikeLvl6[0].x = 450;
	spikeLvl6[0].y = 180;
	spikeLvl6[1].x = 310;
	spikeLvl6[1].y = 350;
	bouncerLvl6.x = 450;
	bouncerLvl6.y = 335;
	bouncerLvl6Up.x = 450;
	bouncerLvl6Up.y = 335;
	//portal properties
	portalLvl6.x = 820;
	portalLvl6.y = 202;
	newPortalLvl6.x = 900;
	newPortalLvl6.y = 372;
	for (int i = 0; i < 4; i++) {
		isLvl6SpikeDeployed[i] = false;
	}
	isLvl6WellDeployed[0] = false;
	isLvl6WellDeployed[1] = false;
	isPortalLvl6Spawned = false;
	isNewPortalLvl6Spawned = false;
	portalLvl6.isDestPortalSpawned = false;
	isBouncerLvl6Triggered = false;
	Player.isFacingRight = true;
	isControlsInverted = false;
	newWidth = 0;
	wellHeight6 = 0;
	wellwidth6 = 0;
	wellBoundary = 0;

	isCheckPointReached[3] = false;

	//isWritten = false;

	//game complete logic
	isGameComplete = false;
	soundCP = 0;

	//timer initialize
	timer = 0;
}



//=============================Mouse Controls===============================//

void lvl6MouseControls(int mx, int my) {
	//backBtn
	bool isBackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isBackbtnClicked) {
		isBackMenu = true;
		enterLvl6 = false;
	}
}

//============================= Lvl1 Checkpoint ========================================//

void drawLvl6Cp(int y) {

	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, cpImageLvl6[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, cpImageLvl6[0]);//upper image
}

void drawLvl6Gover(int y) {
	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, failMenu[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, failMenu[0]);//upper image
}

//=============================Draw========================================//

void drawLvl6() {
	//Background
	iSetColor(155, 75, 20);
	iFilledRectangle(0, 0, screen_widhth, screen_height);
	//Playground
	iSetColor(255, 116, 0);
	iFilledRectangle(lvl6mapBoundaryLeft, lvl6mapBoundaryBottom, 660, 145);
	if (portalLvl6.isDestPortalSpawned){
		iFilledRectangle(lvl6mapBoundaryLeft + 480, lvl6mapBoundaryBottom + 170, newWidth, 150);
		iFilledRectangle(lvl6mapBoundaryLeft + 480 - newWidth, lvl6mapBoundaryBottom + 170, newWidth, 150);

		if (newWidth <= 380)
			newWidth++;
	}
	//Well
	if (isLvl6WellDeployed[0]) {
		iFilledRectangle(655, 0, 60, wellHeight6);
		if (wellHeight6 < lvl6mapBoundaryBottom)
			wellHeight6++;
	}
	//top well boundary
	if (isLvl6WellDeployed[1]) {
		iFilledRectangle(655, 345, wellwidth6, 25);
		iSetColor(155, 75, 20);
		iFilledRectangle(635, lvl6mapBoundaryBottom, 20, wellBoundary);
		iFilledRectangle(715, lvl6mapBoundaryBottom, 20, wellBoundary);

		if (wellwidth6 < 60)
			wellwidth6++;
		if (wellBoundary < 150)
			wellBoundary++;
	}
	//Checkpoint
	if (portalLvl6.isDestPortalSpawned)
		iShowImage(970, 358, 60, 50, checkpoint);

	//BackButton
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	//timer
	drawTimer();



	//============Game over===============
	if (Player.y < -30 || Player.y > lvl6mapBoundarytop - 30)
		isGameOver = true;

	//well trap definitions
	if (Player.x > 600)
		isLvl6WellDeployed[0] = true;
	if (Player.x > 600 && portalLvl6.isDestPortalSpawned)
		isLvl6WellDeployed[1] = true;
	if (!Player.isJumping && Player.x >= 650 && Player.x <= 690) {
		Player.y += Player.gravity;
	}

	//fall level boundary
	if (Player.y < lvl6mapBoundaryBottom) {
		if (Player.x < 650) {
			Player.x = 650;
		}
		if (Player.x > 690) {
			Player.x = 690;
		}
	}
	if (Player.y < 370 && portalLvl6.isDestPortalSpawned) {
		if (Player.x < 650) {
			Player.x = 650;
		}
		if (Player.x > 690) {
			Player.x = 690;
		}
	}
	
	//portal spawn condition
	if (Player.x > 790)
		isPortalLvl6Spawned = true;
	if (Player.x > 870)
		isNewPortalLvl6Spawned = true;
	if (isPortalLvl6Spawned)
		iShowImage(portalLvl6.x, portalLvl6.y, Portal::width, Portal::height, Portal::imageId);
	if (isNewPortalLvl6Spawned)
		iShowImage(newPortalLvl6.x, newPortalLvl6.y, Portal::width, Portal::height, Portal::imageId);
	if (portalLvl6.isDestPortalSpawned) {
		iShowImage(destPortalLvl6.x, destPortalLvl6.y, Portal::width, Portal::height, Portal::imageId);
	}

	if (Player.x > 895 && Player.x < 920 && !Player.isJumping && portalLvl6.isDestPortalSpawned) {
		destPortalLvl6 = destPortalLvl6.teleport(Player, 420, 420);
		Player.isJumping = true;
	}
	if (Player.x > 815 && Player.x < 840 && !Player.isJumping && !portalLvl6.isDestPortalSpawned) {
		portalLvl6.isDestPortalSpawned = true;
		destPortalLvl6 = destPortalLvl6.teleport(Player, 420, 420);
		Player.isJumping = true;
	}
	//===========================Bouncer===============================//
	if (portalLvl6.isDestPortalSpawned && !isBouncerLvl6Triggered)
		iShowImage(bouncerLvl6.x, bouncerLvl6.y, Bouncer::width, Bouncer::height, bouncerLvl6.imageId);
	else if (portalLvl6.isDestPortalSpawned && isBouncerLvl6Triggered)
		iShowImage(bouncerLvl6Up.x, bouncerLvl6Up.y, Bouncer::width, Bouncer::height, bouncerLvl6Up.imageId);

	if (Player.x > 490 && Player.x < 530 && portalLvl6.isDestPortalSpawned){
		isBouncerLvl6Triggered = true;
		Player.jump(20);
	}
	else
		isBouncerLvl6Triggered = false;


	//===========================Spike traps===========================//
	if (!portalLvl6.isDestPortalSpawned && Player.x > 415)
		isLvl6SpikeDeployed[0] = true;
	//spike deploy condition
	if (isLvl6SpikeDeployed[0]) {
		for (int i = 0; i < 2; i++){
			iShowImage(spikeLvl6[0].x + 18 * i, spikeLvl6[0].y, Spike::width, Spike::height, spikeLvl6[0].imageId);
		}
	}
	if (portalLvl6.isDestPortalSpawned) {
		for (int i = 0; i<2; i++) {
			iShowImage(spikeLvl6[1].x + 18 * i, spikeLvl6[1].y, Spike::width, Spike::height, spikeLvl6[1].imageId);
		}
	}
		//bouncer spike deploy condition
	if (Player.x > 490 && portalLvl6.isDestPortalSpawned) {
		for (int i = 0; i < 3; i++) {
			iShowImage(455 + 18 * i, lvl6mapBoundarytop - 30, Spike::width, Spike::height, rotatedSpikeLvl6.imageId);
		}
	}
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 2; j++){
			if (euclideanDist(spikeLvl6[i].x + 35 + 18 * j, spikeLvl6[i].y, Player.x, Player.y) <= Spike::collisionDist)
				isGameOver = true;
		}
	}


	//---------------------Character--------------------------//
	if (!isGameOver || !isGameComplete)
		playerMovements();// character show and movements
	if (portalLvl6.isDestPortalSpawned)
		isControlsInverted = true;
	else
		isControlsInverted = false;
	//---------------------Checkpoint-------------------------//
	if (Player.x > 980) {
		isCheckPointReached[6] = true;
		isGameComplete = true;
	}
	//--------------------------Sound handling--------------------------//
	if (isGameComplete)
		playWSound();
	if (Player.y < lvl6mapBoundaryBottom){
		playGGSound();
	}
	else if (isGameOver)
		playGGSound();

	//boundary set
	if (Player.x < lvl6mapBoundaryLeft)
		Player.x = lvl6mapBoundaryLeft;
	if (Player.x > lvl6mapBoundaryRight)
		Player.x = lvl6mapBoundaryRight;
	if (!portalLvl6.isDestPortalSpawned && Player.x > lvl6mapBoundaryRight - 100)
		Player.x = lvl6mapBoundaryRight - 100;
	if (portalLvl6.isDestPortalSpawned && Player.x < lvl6mapBoundaryLeft + 100)
		Player.x = lvl6mapBoundaryLeft + 100;
}


#endif