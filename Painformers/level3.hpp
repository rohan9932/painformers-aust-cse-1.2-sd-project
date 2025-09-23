#ifndef LEVEL3_H
#define LEVEL3_H
#include "utility.hpp"
#include "character.hpp"
#include "traps.hpp"
#include "menu.hpp"
#include <iostream>
using namespace std;
//==================================Variables=============================//

//Well trap definition
int bridge_x;

//trap class
Spike spikeLvl3;//spike position 722 470
Spike newSpikeLvl3;
Portal portalLvl3;//portal position 817 252
Portal destPortalLvl3;

bool isNewSpikeDeployed;
bool isBridgeDeployed;
bool isPortalLvl3Spawned;

//Map Boundaries
int lvl3mapBoundaryLeft;
int lvl3mapBoundaryRight;
int lvl3mapBoundaryBottom;
int lvl3mapBoundarytop;
//CheckPoint Images
int cpImageLvl3[2];


//==============================Resource load==============================//

void loadLvl3() {
	spikeLvl3.loadSpike(1);
	newSpikeLvl3.loadSpike();
	//CheckPoint Images initialize
	cpImageLvl3[0] = iLoadImage("Images/currentPage/cpMessageLvl3_top.jpg");
	cpImageLvl3[1] = iLoadImage("Images/currentPage/cpMessageLvl3_bottom.jpg");
	//loading portal
	portalLvl3.loadPortal();
	destPortalLvl3.loadPortal();
}




//=============================Initialize=================================//

void lvl3Initialize() {
	lvl3mapBoundaryLeft = 300;
	lvl3mapBoundaryRight = 930;
	lvl3mapBoundaryBottom = 250;
	lvl3mapBoundarytop = 470;
	Player.x = lvl3mapBoundaryLeft + 50;
	Player.y = lvl3mapBoundaryBottom;
	isWellDeployed = false;
	isBridgeDeployed = false;
	isSpikeDeployed = false;
	isNewSpikeDeployed = false;
	bridge_x = 700;
	wellWidth = 0;
	wellHeight = 250;
	spikeLvl3.x = 655;
	spikeLvl3.y = 440;
	newSpikeLvl3.x = 600;
	newSpikeLvl3.y = 230;
	//portal properties
	portalLvl3.x = 820;
	portalLvl3.y = 252;
	isPortalLvl3Spawned = false;
	portalLvl3.isDestPortalSpawned = false;
	Player.isFacingRight = true;
	isControlsInverted = false;

	isCheckPointReached[3] = false;

	//isWritten = false;

	//game complete logic
	isGameComplete = false; 
	soundCP = 0;

	//timer initialize
	timer = 0;
}



//=============================Mouse Controls===============================//

void lvl3MouseControls(int mx, int my) {
	//backBtn
	bool isBackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isBackbtnClicked) {
		isBackMenu = true;
		enterLvl3 = false;
	}
}

//============================= Lvl1 Checkpoint ========================================//

void drawLvl3Cp(int y) {

	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, cpImageLvl3[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, cpImageLvl3[0]);//upper image
}

void drawLvl3Gover(int y) {
	if (y >= 360){
		y = 360;
	}
	//isLvl3GameOver = true;
	iShowImage(0, y - 360, 1280, 360, failMenu[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, failMenu[0]);//upper image
}

//=============================Draw========================================//

void drawLvl3() {
	//Background
	iSetColor(155, 75, 20);
	iFilledRectangle(0, 0, screen_widhth, screen_height);

	//Playground
	iSetColor(255, 116, 0);
	iFilledRectangle(lvl3mapBoundaryLeft, lvl3mapBoundaryBottom, 660, 220);

	//Checkpoint
	iShowImage(880, 238, 60, 50, checkpoint);

	//BackButton
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	//timer
	drawTimer();


	//---------------Well as trap-----------------------//
	if (Player.x > 500) {
		isWellDeployed = true;
	}
	//wellHeight = 250;
	if (isWellDeployed){
		iSetColor(255, 116, 0);
		iFilledRectangle(700, 0, wellWidth, wellHeight);
		if (wellWidth < 50){
			wellWidth++;
		}
	}
	//bridge on well
	if (Player.x > 650)
		isBridgeDeployed = true;
	if (isBridgeDeployed) {
		iSetColor(155, 75, 20);
		iLine(700, 250, bridge_x, 250);
	}
	if (bridge_x <= 750)
		bridge_x++;

	//============Game over===============
	if (Player.y >  440) {
		isWellDeployed = false;
		isSpikeDeployed = false;
		isGameOver = true;
	}

	//up 
	if (Player.isJumping && Player.x >= 685 && Player.x <= 735) {
		isSpikeDeployed = true;
		Player.y -= Player.gravity;
	}

	//portal spawn condition
	if (Player.x > 790)
		isPortalLvl3Spawned = true;
		//teleport image 820
	if (isPortalLvl3Spawned)
			iShowImage(portalLvl3.x, portalLvl3.y, Portal::width, Portal::height, Portal::imageId);
	
	if (portalLvl3.isDestPortalSpawned) {
		iShowImage(destPortalLvl3.x, destPortalLvl3.y, Portal::width, Portal::height, Portal::imageId);
	}

	if (Player.x > 815 && Player.x < 840 && !Player.isJumping) {
		portalLvl3.isDestPortalSpawned = true;
		destPortalLvl3 = destPortalLvl3.teleport(Player, 420, 300);
		Player.isJumping = true;
	}

	//fall level boundary
	if (isSpikeDeployed) {
		if (Player.x < 685) {
			Player.x = 685;
		}
		if (Player.x > 735) {
			Player.x = 735;
		}
	}
	//===========================Spike traps===========================//
	//spike deploy condition
	if (isSpikeDeployed) {
		for (int i = 0; i < 3; i++){
			iShowImage(spikeLvl3.x + 18 * i, spikeLvl3.y, Spike::width, Spike::height, spikeLvl3.imageId);
		}
	}
	//new spike deploy condition
	if (portalLvl3.isDestPortalSpawned && Player.x > 530)
		isNewSpikeDeployed = true;
	if (isNewSpikeDeployed) {
		iShowImage(newSpikeLvl3.x, newSpikeLvl3.y, Spike::width, Spike::height, newSpikeLvl3.imageId);
	}
	if (euclideanDist(newSpikeLvl3.x + 35, newSpikeLvl3.y, Player.x, Player.y) <= Spike::collisionDist && isNewSpikeDeployed)
		isGameOver = true;

	//---------------------Character--------------------------//
	if (!isGameOver || !isGameComplete)
		playerMovements();// character show and movements

	//---------------------Checkpoint-----------
	if (Player.x > 890) {
		isCheckPointReached[3] = true;
		isWellDeployed = false;
		isSpikeDeployed = false;
		isGameComplete = true;
	}
	//--------------------------Sound handling--------------------------//
	if (isGameComplete)
		playWSound();
	if (Player.y > lvl3mapBoundaryBottom + 50) {
		playGGSound();
	}
	else if (isGameOver)
		playGGSound();

	//boundary set
	if (Player.x < lvl3mapBoundaryLeft)
		Player.x = lvl3mapBoundaryLeft;
	if (Player.x > lvl3mapBoundaryRight)
		Player.x = lvl3mapBoundaryRight;
}

#endif