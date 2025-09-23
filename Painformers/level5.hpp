#ifndef LEVEL5_H
#define LEVEL5_H
#include "utility.hpp"
#include "character.hpp"
#include "traps.hpp"
#include "menu.hpp"
#include <iostream>
using namespace std;



//===========================Variables========================//

//Well trap definition
int wellHeight5 = 0;
int wellWidth5 = 0;

//Map Boundaries
int lvl5mapBoundaryLeft;
int lvl5mapBoundaryRight;
int lvl5mapBoundaryBottom;
int lvl5mapBoundarytop;
//CheckPoint Images
int cpImageLvl5[2];

//Portals
Portal lvl5Portal1;
Portal destLvl5Portal1;
Portal lvl5Portal2;
Portal destLvl5Portal2;
bool showLvl5Portal1;
bool showLvl5Portal2;

//Block
MovingBlock lvl5Block;
bool isBlockDeployed;
bool isBlockRunning;

//Spike
Spike spikeLvl5[2];
bool deploySpike;

//Bouncer
Bouncer lvl5Bouncer;
Bouncer lvl5BouncerUp;
bool isBouncerLvl5Triggered;
//==========================Load Images=======================//

void loadLvl5() {
	//CheckPoint Images initialize
	cpImageLvl5[0] = iLoadImage("Images/currentPage/cpMessageLvl5_top.jpg");
	cpImageLvl5[1] = iLoadImage("Images/currentPage/cpMessageLvl5_bottom.jpg");
	lvl5Portal1.loadPortal();
	destLvl5Portal1.loadPortal();
	lvl5Portal2.loadPortal();
	destLvl5Portal2.loadPortal();
	lvl5Bouncer.loadBouncer();
	lvl5BouncerUp.loadBouncer(1);
	for (int i = 0; i < 2; i++) {
		spikeLvl5[i].loadSpike();
	}

	isCheckPointReached[5] = false;
}



//===========================Initialize=======================//

void lvl5Initialize() {
	lvl5mapBoundaryLeft = 250;
	lvl5mapBoundaryRight = 1030;
	lvl5mapBoundaryBottom = 200;
	lvl5mapBoundarytop = 520;
	Player.x = lvl5mapBoundaryLeft + 120;
	Player.y = lvl5mapBoundaryBottom;
	Player.isFacingRight = true;
	//portal properties
	showLvl5Portal1 = false;
	showLvl5Portal2 = false;
	lvl5Portal1.x = lvl5mapBoundaryLeft + 20;
	lvl5Portal1.y = 70;
	lvl5Portal2.x = 780;
	lvl5Portal2.y = 205;
	lvl5Portal1.isDestPortalSpawned = false;
	lvl5Portal2.isDestPortalSpawned = false;
	//Block properties
	lvl5Block.x = lvl5mapBoundaryLeft + 780;
	lvl5Block.y = lvl5mapBoundaryBottom;
	lvl5Block.move = 1000;
	lvl5Block.speed = 1;
	lvl5Block.tmpMove = 0;
	lvl5Block.triger_for_char = false;
	isBlockDeployed = false;
	isBlockRunning = false;
	//Bouncer
	lvl5Bouncer.x = lvl5mapBoundaryRight - 190;
	lvl5Bouncer.y = lvl5mapBoundaryBottom - 35;
	lvl5BouncerUp.x = lvl5mapBoundaryRight - 190;
	lvl5BouncerUp.y = lvl5mapBoundaryBottom - 35;
	//spike
	for (int i = 0; i < 2; i++) {
		spikeLvl5[i].x = 650 + i*18;
		spikeLvl5[i].y = 180;
	}
	deploySpike = false;

	//isWritten = false;

	//game complete logic
	isGameComplete = false;
	soundCP = 0;

	//timer initialize
	timer = 0;

	if (isControlsInverted) {
		isControlsInverted = !isControlsInverted;
	}
}


//==========================Mouse Controls====================//

void lvl5MouseControls(int mx, int my) {
	//backBtn
	bool isBackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isBackbtnClicked) {
		isBackMenu = true;
		enterLvl5 = false;
	}
}

//========================Game Over Logics====================//
void drawLvl5Cp(int y) {

	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, cpImageLvl5[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, cpImageLvl5[0]);//upper image
}

void drawLvl5Gover(int y) {
	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y - 360, 1280, 360, failMenu[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, failMenu[0]);//upper image
}




//==========================Draw=============================//

void drawLvl5() {
	//Background
	iSetColor(155, 75, 20);
	iFilledRectangle(0, 0, screen_widhth, screen_height);


	//Playground
	iSetColor(255, 116, 0);
	iFilledRectangle(lvl5mapBoundaryLeft, lvl5mapBoundaryBottom, 780, 320);

	iSetColor(155, 75, 20); //the box where checkpoint lies
	iFilledRectangle(lvl5mapBoundaryRight - 100, lvl5mapBoundaryBottom, 100, 100);

	//Checkpoint
	iShowImage(lvl5mapBoundaryRight - 90, lvl5mapBoundaryBottom + 88, 60, 50, checkpoint);

	//BackButton
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	//timer
	drawTimer();


	//Well in the beginning of the map
	iSetColor(255, 116, 0);
	iFilledRectangle(lvl5mapBoundaryLeft, 0, 70, 200);


	//Well part in the start
	if (Player.x < lvl5mapBoundaryLeft + 50) {
		Player.y -= 0.3;
	}
	//portal1
	if (Player.y <= 120) {
		showLvl5Portal1 = true;
	}
	if (showLvl5Portal1) {
		iShowImage(lvl5Portal1.x, lvl5Portal1.y, Portal::width, Portal::height, Portal::imageId);
	}
	if (lvl5Portal1.isDestPortalSpawned) {
		iShowImage(destLvl5Portal1.x, destLvl5Portal1.y, Portal::width, Portal::height, Portal::imageId);
	}

	if (Player.y < 90 && Player.y > 70) {
		lvl5Portal1.isDestPortalSpawned = true;
		destLvl5Portal1 = lvl5Portal1.teleport(Player, 600, 250);
		Player.isJumping = true;
	}

	//portal2
	if (Player.x >= 740) {
		showLvl5Portal2 = true;
	}
	if (showLvl5Portal2) {
		iShowImage(lvl5Portal2.x, lvl5Portal2.y, Portal::width, Portal::height, Portal::imageId);
	}
	if (lvl5Portal2.isDestPortalSpawned) {
		iShowImage(destLvl5Portal2.x, destLvl5Portal2.y, Portal::width, Portal::height, Portal::imageId);
	}

	if (Player.x > 775 && Player.x < 800 && !Player.isJumping) {
		lvl5Portal2.isDestPortalSpawned = true;
		destLvl5Portal2 = lvl5Portal1.teleport(Player, 500, 215);
		Player.isJumping = true;
	}

	//Spike
	if (Player.x >= 650) {
		deploySpike = true;
	}

	if (deploySpike) {
		for (int i = 0; i < 2; i++) {
			iShowImage(spikeLvl5[i].x, spikeLvl5[i].y, Spike::width, Spike::height, spikeLvl5[i].imageId);
		}
	}


	//Trap collision
	for (int i = 0; i < 2; i++) {
		if (euclideanDist(spikeLvl5[i].x + 35, spikeLvl5[i].y, Player.x, Player.y) <= Spike::collisionDist) {
			isGameOver = true;
		}
	}
	//Block
	if (Player.x > lvl5mapBoundaryLeft + 180 && Player.x < lvl5mapBoundaryLeft + 200){
		isBlockRunning = true;
	}
	if (Player.x > lvl5mapBoundaryLeft + 140){
		isBlockDeployed = true; 
	}
	if (isBlockRunning){
		if (lvl5Block.x == Player.x + 25){
			lvl5Block.triger_for_char = true;
		}
		lvl5Block.block_playerMove();

	}
	if (isBlockDeployed){
		iSetColor(155, 75, 20);
		iFilledRectangle(lvl5Block.x, lvl5Block.y, 30, 80);
	}
	//Bouncer
	
	if (isBouncerLvl5Triggered) {
		Player.jump(10);
	}

	if (!isBouncerLvl5Triggered)
		iShowImage(lvl5Bouncer.x, lvl5Bouncer.y, Bouncer::width, Bouncer::height, lvl5Bouncer.imageId);
	else {
		iShowImage(lvl5BouncerUp.x, lvl5BouncerUp.y, Bouncer::width, Bouncer::height, lvl5BouncerUp.imageId);
	}

	if (Player.x > lvl5mapBoundaryRight - 150 && Player.x < lvl5mapBoundaryRight - 125 && Player.y == lvl5mapBoundaryBottom){
		isBouncerLvl5Triggered = true;
	}
	else{
		isBouncerLvl5Triggered = false;
	}
	//Checkpoint //966 292 
	if (Player.x > 966 && Player.x < 973) {
		isCheckPointReached[5] = true;
		isGameComplete = true;
	}
	//--------------------------Sound handling--------------------------//
	if (isGameComplete)
		playWSound();
	if (Player.y < lvl5mapBoundaryBottom){
		playGGSound();
	}
	else if (isGameOver)
		playGGSound();

	//boundary check//929 300
	if (Player.x > 910 && Player.x < 920 && Player.y == 300 ){
		Player.isJumping = true;
		Player.updateJump(lvl5mapBoundaryBottom);
	}


	//Character show and movements
	if (!isGameOver || !isGameComplete)
		playerMovements();


	/*
	Need to work on this segment after implementing the bounce function to reach the checkpoint
	need to adjust boundary as like when the player is bouncing the left boundary will increase
	*/
	//boundary set
	if (Player.x < lvl5mapBoundaryLeft)
		Player.x = lvl5mapBoundaryLeft;
	if ((Player.y < lvl5mapBoundaryBottom + 100) && (Player.x > (lvl5mapBoundaryRight - 130)))
		Player.x = lvl5mapBoundaryRight - 130;
	if ((Player.y >= lvl5mapBoundaryBottom + 100) && (Player.x > lvl5mapBoundaryRight - 40)) {
		Player.x = lvl5mapBoundaryRight - 40;
	}
}

#endif