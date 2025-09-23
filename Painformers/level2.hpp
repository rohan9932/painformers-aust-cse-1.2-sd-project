#ifndef LEVEL2_H
#define LEVEL2_H
#include "utility.hpp"
#include "character.hpp"
#include "traps.hpp"
#include "menu.hpp"
#include<iostream>
using namespace std;


//=======================Variables============================//
//Traps
Spike spikeLvl2;
Spike rotatedSpikeLvl2(1);
Bouncer bouncerLvl2;
Bouncer bouncerLvl2Up(1);
Portal portal;
Portal destPortal;

bool isBouncerTriggered;

//Map Boundaries
int lvl2mapBoundaryLeft;
int lvl2mapBoundaryRight;
int lvl2mapBoundaryBottom;
int lvl2mapBoundarytop;
//CheckPoint Images
int cpImageLvl2[2];


//======================Initialize============================//
void lvl2Initialize() {
	lvl2mapBoundaryLeft = 200;
	lvl2mapBoundaryRight = 1030;
	lvl2mapBoundaryBottom = 250;
	lvl2mapBoundarytop = 470;
	Player.x = lvl2mapBoundaryLeft + 50;
	Player.y = lvl2mapBoundaryBottom;
	spikeLvl2.x = 550;
	spikeLvl2.y = 230;
	Player.isFacingRight = true;
	portal.x = 750;
	portal.y = 250;
	portal.isDestPortalSpawned = false;
	isBouncerTriggered = false;
	isControlsInverted = false;

	isCheckPointReached[2] = false;

	//isWritten = false;

	//game complete logic
	isGameComplete = false;
	soundCP = 0;

	//timer initialize
	timer = 0;
}


//======================Load Images=============================//
void loadLvl2() {
	spikeLvl2.loadSpike();
	rotatedSpikeLvl2.loadSpike(1);
	bouncerLvl2.loadBouncer();
	bouncerLvl2Up.loadBouncer(1);
	portal.loadPortal();
	cpImageLvl2[0] = iLoadImage("Images/currentPage/cpMessageLvl2_top.jpg");
	cpImageLvl2[1] = iLoadImage("Images/currentPage/cpMessageLvl2_bottom.jpg");
}


//======================Mouse Controls=======================//
void lvl2MouseControls(int mx, int my) {
	//backBtn
	bool isBackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isBackbtnClicked) {
		isBackMenu = true;
		enterLvl2 = false;
	}
}


//======================Game over logics====================//
void drawLvl2Cp(int y) {

	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, cpImageLvl2[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, cpImageLvl2[0]);//upper image
}

void drawLvl2Gover(int y) {
	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, failMenu[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, failMenu[0]);//upper image
}


//======================Draw================================//
void drawLvl2() {
	//Background
	iSetColor(155, 75, 20);
	iFilledRectangle(0, 0, screen_widhth, screen_height);

	//Playground
	iSetColor(255, 116, 0);
	iFilledRectangle(lvl2mapBoundaryLeft, lvl2mapBoundaryBottom, 860, 220);

	//Checkpoint
	iShowImage(980, 238, 60, 50, checkpoint);

	//BackButton
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	//timer
	drawTimer();


	//bouncer
	if (!isBouncerTriggered)
		iShowImage(400, 215, Bouncer::width, Bouncer::height, bouncerLvl2.imageId);
	else {
		iShowImage(400, 215, Bouncer::width, Bouncer::height, bouncerLvl2Up.imageId);
		if (Player.x < 445)
			Player.x = 445;
		if (Player.x > 485)
			Player.x = 485;
	}

	if (Player.x >= 445 && Player.x <= 485 && !Player.isJumping) {
		Player.y -= Player.gravity;
		isBouncerTriggered = true;
	}
	
	//--------------------------Spike Trap--------------------------------//
	//spike move
	if (Player.x >= 545 && spikeLvl2.x <= 590) {
		spikeLvl2.x++;
	}
	iShowImage(spikeLvl2.x, spikeLvl2.y, Spike::width, Spike::height, spikeLvl2.imageId);
	//test rotated spike
	if (isBouncerTriggered){
		for (int i = 0; i < 3; i++) {
			iShowImage(410 + 18 * i, lvl2mapBoundarytop - 30, Spike::width, Spike::height, rotatedSpikeLvl2.imageId);
			Player.isJumping = false;
		}
	}
	//--------------------------game over caused by spike-----------------//
	if (euclideanDist(spikeLvl2.x + 35, spikeLvl2.y, Player.x, Player.y) <= Spike::collisionDist)
		isGameOver = true;
	if (Player.y > lvl2mapBoundarytop - 30)
		isGameOver = true;


	//--------------------------test portal-------------------------------//
	/*
	int a = iLoadImage("Images/Traps/portal.png");
	iShowImage(750, 250, 40, 40, a);
	//portal logics
	//Portal x,y = 750, 250
	//Portal size = 30x30
	if (Player.x > 740 && Player.x < 770 && !Player.isJumping) {
		Player.x = 420;
		Player.y = 300;
		isDestPortalSpawned = true;
		Player.isJumping = true;
	}
	//spawn destination portal
	if (isDestPortalSpawned)
		iShowImage(420, 300, 40, 40, a);
	*/
	//default portal
	iShowImage(portal.x, portal.y, Portal::width, Portal::height, Portal::imageId); 

	//check collsion
	if (Player.x > 740 && Player.x < 770 && !Player.isJumping) {
		destPortal = portal.teleport(Player, 420, 300);
		Player.isJumping = true;
	}

	//spawn dest Portal(if entered)
	if (portal.isDestPortalSpawned) {
		iShowImage(destPortal.x, destPortal.y, Portal::width, Portal::height, Portal::imageId);
	}

	//--------------------------Player Movements------------------------//
	if (!isGameOver || !isGameComplete)
		playerMovements();// character show and movements

	//--------------------------Checkpoint------------------------------//
	if (Player.x > 980) {
		isCheckPointReached[2] = true;
		isGameComplete = true;
	}
	//--------------------------Sound handling--------------------------//
	if (isGameComplete)
		playWSound();
	if (isGameOver)
		playGGSound();
	//--------------------------Boundary Set----------------------------//
	//boundary set
	if (Player.x < lvl2mapBoundaryLeft)
		Player.x = lvl2mapBoundaryLeft;
	if (Player.x > lvl2mapBoundaryRight)
		Player.x = lvl2mapBoundaryRight;
}

#endif