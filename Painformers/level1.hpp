#ifndef LEVEL1_H
#define LEVEL1_H
#include "utility.hpp"
#include "character.hpp"
#include "traps.hpp"
#include "menu.hpp"
#include <iostream>
using namespace std;
//==================================Variables=============================//

//Well trap definition
int wellHeight = 0;
int wellWidth = 0;
Spike spikeLvl1;

//Map Boundaries
int lvl1mapBoundaryLeft;
int lvl1mapBoundaryRight;
int lvl1mapBoundaryBottom;
int lvl1mapBoundarytop;
//CheckPoint Images
int cpImageLvl1[2];

//==============================Resource load==============================//

void loadLvl1() {
	spikeLvl1.loadSpike();
	//CheckPoint Images initialize
	cpImageLvl1[0] = iLoadImage("Images/currentPage/cpMessageLvl1_top.jpg");
	cpImageLvl1[1] = iLoadImage("Images/currentPage/cpMessageLvl1_bottom.jpg");
}




//=============================Initialize=================================//

void lvl1Initialize() {
	lvl1mapBoundaryLeft = 300;
	lvl1mapBoundaryRight = 930;
	lvl1mapBoundaryBottom = 250;
	lvl1mapBoundarytop = 470;
	Player.x = lvl1mapBoundaryLeft + 50;
	Player.y = lvl1mapBoundaryBottom;
	isWellDeployed = false;
	isSpikeDeployed = false;
	wellWidth = 0;
	spikeLvl1.x = 770;
	spikeLvl1.y = 230;
	Player.isFacingRight = true;
	isControlsInverted = false;

	isCheckPointReached[1] = false;

	//isWritten = false;

	//game complete logic
	isGameComplete = false;
	soundCP = 0;
	timer = 0; //initialize timer while entering into a game
}



//=============================Mouse Controls===============================//

void lvl1MouseControls(int mx, int my) {
	//backBtn
	bool isBackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isBackbtnClicked) {
		isBackMenu = true;
		enterLvl1 = false;
	}
}

//============================= Lvl1 Checkpoint ========================================//

void drawLvl1Cp(int y) {

	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, cpImageLvl1[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, cpImageLvl1[0]);//upper image
}

void drawLvl1Gover(int y) {
	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, failMenu[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, failMenu[0]);//upper image
}



//=============================Draw========================================//

void drawLvl1() {
	//Background
	iSetColor(155, 75, 20);
	iFilledRectangle(0, 0, screen_widhth, screen_height);

	//Playground
	iSetColor(255, 116, 0);
	iFilledRectangle(lvl1mapBoundaryLeft, lvl1mapBoundaryBottom, 660, 220);

	//Checkpoint
	iShowImage(880, 238, 60, 50, checkpoint);

	//BackButton
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	//timer
	drawTimer();


	//---------------Well 1 as trap-----------------------//
	if (Player.x > 650) {
		isWellDeployed = true;
	}

	wellHeight = 250;
	if (isWellDeployed){
		iSetColor(255, 116, 0);
		iFilledRectangle(700, 0, wellWidth, wellHeight);
		if (wellWidth < 50){
			wellWidth++;
		}
	}


	//============Game over===============
	if (Player.y < -30) {
		isWellDeployed = false;
		isSpikeDeployed = false;
		isGameOver = true;
	}
	
	//falling
	if (Player.x >= 690 && Player.x <= 730 && !Player.isJumping){
		Player.y += Player.gravity;
	}
	//fall level boundary
	if (Player.y < lvl1mapBoundaryBottom) {
		if (Player.x < 690) {
			Player.x = 690;
		}
		if (Player.x > 725) {
			Player.x = 725;
		}
	}

	//--------------sudden trap-------------------------//
	if (Player.x >= 750) {
		isSpikeDeployed = true;
	}

	if (isSpikeDeployed) {
		iShowImage(spikeLvl1.x, spikeLvl1.y, Spike::width, Spike::height, spikeLvl1.imageId);
	}


	//---------------Character--------------------------//
	if (!isGameOver || !isGameComplete)
		playerMovements();// character show and movements



	//-------------trapCollision------------
	if (euclideanDist(spikeLvl1.x + 35, spikeLvl1.y, Player.x, Player.y) <= Spike::collisionDist) {
		//will add animation later
		isWellDeployed = false;
		isSpikeDeployed = false;
		isGameOver = true;
		//mciSendString("play wellM from 0", NULL, 0, NULL);
	}

	//--------------Checkpoint-----------
	if (Player.x > 890) {
		isCheckPointReached[1] = true;
		isWellDeployed = false;
		isSpikeDeployed = false;
		isGameComplete = true;
	}

	//--------------------------Sound handling--------------------------//
	if (isGameComplete)
		playWSound();
	if (Player.y < lvl1mapBoundaryBottom)
		playGGSound();
	else if (isGameOver)
		playGGSound();

	//boundary set
	if (Player.x < lvl1mapBoundaryLeft)
		Player.x = lvl1mapBoundaryLeft;
	if (Player.x > lvl1mapBoundaryRight)
		Player.x = lvl1mapBoundaryRight;
}

#endif