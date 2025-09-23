#ifndef LEVEL4_H
#define LEVEL4_H
#include "utility.hpp"
#include "character.hpp"
#include "traps.hpp"
#include "menu.hpp"
#include <iostream>
using namespace std;

//==================================Variables=============================//

Spike spikeLvl4[3];
Spike rotatedSpikeLvl4(1);
Bouncer bouncerLvl4[3];
Bouncer bouncerLvl4Up[3];

bool isBouncerLvl4Triggered[3];
bool isLvl4WellDeployed;
bool isSpikeMoved[2];

//Map Boundaries
int lvl4mapBoundaryLeft;
int lvl4mapBoundaryRight;
int lvl4mapBoundaryBottom;
int lvl4mapBoundarytop;
//CheckPoint Images
int cpImageLvl4[2];


//==============================Resource load==============================//

void loadLvl4() {
	for (int i = 0; i < 3; i++) {
		spikeLvl4[i].loadSpike();
		bouncerLvl4[i].loadBouncer();
		bouncerLvl4Up[i].loadBouncer(1);
	}
	rotatedSpikeLvl4.loadSpike(1);
	//CheckPoint Images initialize
	cpImageLvl4[0] = iLoadImage("Images/currentPage/cpMessageLvl4_top.jpg");
	cpImageLvl4[1] = iLoadImage("Images/currentPage/cpMessageLvl4_bottom.jpg");
}




//=============================Initialize=================================//

void lvl4Initialize() {
	lvl4mapBoundaryLeft = 250;
	lvl4mapBoundaryRight = 1030;
	lvl4mapBoundaryBottom = 250;
	lvl4mapBoundarytop = 470;
	Player.x = lvl4mapBoundaryLeft + 70;
	Player.y = lvl4mapBoundaryBottom;
	isSpikeDeployed = false;
	isSpikeMoved[0] = false;
	isSpikeMoved[1] = false;
	isLvl4WellDeployed = false;
	for (int i = 0; i < 3; i++){
		spikeLvl4[i].x = 450 + i * 150;
		spikeLvl4[i].y = 230;
		bouncerLvl4[i].x = 390 + i * 150;
		bouncerLvl4[i].y = 215;
		bouncerLvl4Up[i].x = 390 + i * 150;
		bouncerLvl4Up[i].y = 215;
		isBouncerLvl4Triggered[i] = false;
	}
	Player.isFacingRight = true;
	isControlsInverted = true;

	isCheckPointReached[4] = false;

	//isWritten = false;

	//game complete logic
	isGameComplete = false; 
	soundCP = 0;

	//timer
	timer = 0;
}



//=============================Mouse Controls===============================//

void lvl4MouseControls(int mx, int my) {
	//backBtn
	bool isBackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isBackbtnClicked) {
		isBackMenu = true;
		enterLvl4 = false;
	}
}

//============================= Lvl1 Checkpoint ========================================//

void drawLvl4Cp(int y) {

	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, cpImageLvl4[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, cpImageLvl4[0]);//upper image
}

void drawLvl4Gover(int y) {
	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, failMenu[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, failMenu[0]);//upper image
}



//=============================Draw========================================//

void drawLvl4() {
	//Background
	iSetColor(155, 75, 20);
	iFilledRectangle(0, 0, screen_widhth, screen_height);

	//Playground
	iSetColor(255, 116, 0);
	iFilledRectangle(lvl4mapBoundaryLeft, lvl4mapBoundaryBottom, 780, 220);

	//well
	if (isLvl4WellDeployed){
		for (int i = 0; i < lvl4mapBoundaryBottom; i++){
			iFilledRectangle(lvl4mapBoundaryLeft, 0, 60, lvl4mapBoundaryBottom);
		}
	}
	//Checkpoint
	iShowImage(950, 238, 60, 50, checkpoint);

	//BackButton
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	//Timer
	drawTimer();


	//============Game over===============

	//---------------Spike------------------------------//
	for (int i = 0; i < 2; i++) {
		iShowImage(spikeLvl4[i].x, spikeLvl4[i].y, Spike::width, Spike::height, spikeLvl4[i].imageId);
	}
	for (int i = 0; i < 2; i++) {
		if (isSpikeMoved[i])
			iShowImage(spikeLvl4[i].x + 18, spikeLvl4[i].y, Spike::width, Spike::height, spikeLvl4[i].imageId);
	}
	if (Player.x < 765) {
		iShowImage(spikeLvl4[2].x, spikeLvl4[2].y, Spike::width, Spike::height, spikeLvl4[2].imageId);
	}
	if (isBouncerLvl4Triggered[2]) {
		Player.jump(20);
	}
	if (Player.x > 730) {
		for (int i = 0; i < 3; i++) {
			iShowImage(700 + 18 * i, lvl4mapBoundarytop - 30, Spike::width, Spike::height, rotatedSpikeLvl4.imageId);
		}
	}
	//----------------Well-------------------------------//
	if (Player.x < lvl4mapBoundaryLeft + 40){
		isLvl4WellDeployed = true;
	}
	if (Player.x <= lvl4mapBoundaryLeft + 40) {
		Player.y--;
	}
	if (Player.y < lvl4mapBoundaryBottom) {
		if (Player.x > lvl4mapBoundaryLeft + 40)
			Player.x = lvl4mapBoundaryLeft + 40;
	}
	//----------------bouncer----------------------------//
	for (int i = 0; i < 3; i++) {
		if (!isBouncerLvl4Triggered[i])
			iShowImage(bouncerLvl4[i].x, bouncerLvl4[i].y, Bouncer::width, Bouncer::height, bouncerLvl4[2].imageId);
		else {
			iShowImage(bouncerLvl4Up[i].x, bouncerLvl4Up[i].y, Bouncer::width, Bouncer::height, bouncerLvl4Up[2].imageId);
		}
	}
	for (int i = 0; i < 3; i++) {
		if (Player.x > 430 + i * 150 && Player.x < 470 + i * 150){
			isBouncerLvl4Triggered[i] = true;
	}
		else
			isBouncerLvl4Triggered[i] = false;
	}
	for (int i = 0; i < 2; i++) {
		if (Player.x > 430 + i * 150 && Player.x < 470 + i * 150){
			Player.jump(8);
			isSpikeMoved[i] = true;
		}
	}

	//---------------Character--------------------------//
	if (!isGameOver || !isGameComplete)
		playerMovements();// character show and movements



	//-------------trapCollision------------
	for (int i = 0; i < 2; i++) {
		if (euclideanDist(spikeLvl4[i].x + 35, spikeLvl4[i].y, Player.x, Player.y) <= Spike::collisionDist) {
			isGameOver = true;
		}
		if (euclideanDist(spikeLvl4[i].x + 35 + 18, spikeLvl4[i].y, Player.x, Player.y) <= Spike::collisionDist) {
			isGameOver = true;
		}
	}
	if (Player.y > lvl4mapBoundarytop - 30) {
		isGameOver = true;
	}
	if (Player.y < -30) {
		isGameOver = true;
	}
	//--------------Checkpoint-----------
	if (Player.x > 960) {
		isCheckPointReached[4] = true;
		isGameComplete = true;
	}
	//--------------------------Sound handling--------------------------//
	if (isGameComplete)
		playWSound();
	if (Player.y < lvl4mapBoundaryBottom){
		playGGSound();
	}
	else if (isGameOver)
		playGGSound();

	//boundary set
	if (Player.x < lvl4mapBoundaryLeft)
		Player.x = lvl4mapBoundaryLeft;
	if (Player.x > lvl4mapBoundaryRight)
		Player.x = lvl4mapBoundaryRight;
}


#endif