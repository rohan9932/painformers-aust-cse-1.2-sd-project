#include "iGraphics.h"
#include <iostream>
#include "utility.hpp"
#include "menu.hpp"
#include "character.hpp"
#include "traps.hpp"
#include "level1.hpp"
#include "level2.hpp"
#include "level3.hpp"
#include "level4.hpp"
#include "level5.hpp"
#include "level6.hpp"
using namespace std;

int tmpCP = 0;
int tmpGover = 0;

//for safety of writing
bool isWritten = false;
bool call = false;
int counter; // to handle the garbage writing. we write it only 2, 3 times;

//timer
int startTime;
int endTime;
int needTime;
int scoreTime(int start, int finish){
	int result =  finish - start;
	cout << "time : " << result << endl;
	//cout << "Here is the first time : " << start << endl;
	//cout << "Here is the last time : " << finish << endl<<endl;
	//cout << "isWritten : "<<isWritten<< endl;
	return result;
}

//:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::Idraw Here::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::://

//==============================USER DEFINED FUNCTIONS=========================//

void initialization() {
	if (isHomeMenu) {
		homeMenuInitialize();
	}
	else if (isLevelMenu) {
		levelMenuInitialize();
	} 
	else if (isHallOfFameMenu) {
		hallOfFameMenuInitialize();
	}
	else if (enterLvl1) {
		
		lvl1Initialize();
		if (needTime == 0)
			needTime = 1;
		isWritten = false;
		counter = 0;
	}
	else if (enterLvl2) {
		lvl2Initialize();
		if (needTime == 0)
			needTime = 1;
		isWritten = false;
		counter = 0;
	}
	else if (enterLvl3) {
		lvl3Initialize();
		if (needTime == 0)
			needTime = 1;
		isWritten = false;
		counter = 0;
	}
	else if (enterLvl4) {
		lvl4Initialize();
		if (needTime == 0)
			needTime = 1;
		isWritten = false;
		counter = 0;
	}
	else if (enterLvl5) {
		lvl5Initialize();
		if (needTime == 0)
			needTime = 1;
		isWritten = false;
		counter = 0;
	}
	else if (enterLvl6) {
		lvl6Initialize();
		if (needTime == 0)
			needTime = 1;
		isWritten = false;
		counter = 0;
	}

}


//------------Player state------------//
void PlayerStateTimer() {
	bool moving = false;

	//for press and hold function
	if (!isControlsInverted) {
		if (GetAsyncKeyState('D') & 0x8000) {
			Player.isMovingRight = true;
			Player.isFacingRight = true;
			Player.runRight();
			moving = true;
		}
		else if (GetAsyncKeyState('A') & 0x8000) {
			Player.isMovingLeft = true;
			Player.isFacingRight = false;
			Player.runLeft();
			moving = true;
		}
		else {
			Player.isMovingRight = false;
			Player.isMovingLeft = false;
		}
	}
	else {
		if (GetAsyncKeyState('A') & 0x8000) {
			Player.isMovingRight = true;
			Player.isFacingRight = true;
			Player.runRight();
			moving = true;
		}
		else if (GetAsyncKeyState('D') & 0x8000) {
			Player.isMovingLeft = true;
			Player.isFacingRight = false;
			Player.runLeft();
			moving = true;
		}
		else {
			Player.isMovingRight = false;
			Player.isMovingLeft = false;
		}
	}
	if (moving && !Player.isJumping)
		//"running frame" changing index
		Player.runFrame = (Player.runFrame + 1) % 6;

	if (enterLvl1) {
		if (needTime == 0)
			needTime = 1;
		Player.updateJump(250); // Pass the ground of [Y-axis]
	}
	if (enterLvl2) {
		if (needTime == 0)
			needTime = 1;
		Player.updateJump(250);
	}
	if (enterLvl3) {
		if (needTime == 0)
			needTime = 1;
		Player.updateJump(250);
	}
	if (enterLvl4) {
		if (needTime == 0)
			needTime = 1;
		Player.updateJump(250);
	}
	if (enterLvl5) {
		if (needTime == 0)
			needTime = 1;
		if (Player.x >= lvl5mapBoundaryRight - 120)
			Player.updateJump(300);
		else
			Player.updateJump(200);
	}
	if (enterLvl6) {
		if (needTime == 0)
			needTime = 1;
		if (portalLvl6.isDestPortalSpawned)
			Player.updateJump(370);
		else
			Player.updateJump(200);
	}
	if (isLevelMenu){
		if (needTime == 3){
			needTime = 0;
		}
	}
}

//will load all the images at first
void iLoadAllImages() {
	loadCharacter();
	loadUtility();
	menuLoad();
	loadLvl1();
	loadLvl2();
	loadLvl3();
	loadLvl4();
	loadLvl5();
	loadLvl6();

}


void iDraw()
{
	iClear();
	//---------------Menu----------------//
	if (isHomeMenu) {
		drawHomeMenu();
	}
	
	else if (isLevelMenu) {
		drawLvlMenu();
	}
	else if (isInstructionsMenu) {
		drawInstructionsMenu();
	}
	else if (isCreditsMenu) {
		drawCreditsMenu();
	}
	else if (isHallOfFameMenu) {
		drawHallOfFameMenu();
	}
	else if (isBackMenu) {
		drawBackMenu();
	}
	
	//--------------Levels-----------------//
	else if (enterLvl1) {
		drawLvl1();
	}
	else if (enterLvl2) {
		drawLvl2();
	}
	else if (enterLvl3) {
		drawLvl3();
	}
	else if (enterLvl4) {
		drawLvl4();
	}
	else if (enterLvl5) {
		drawLvl5();
	}
	else if (enterLvl6) {
		drawLvl6();
	}
	

	//----------------GameOver and GameFinish Animation Logic-------------------//
	if (isGameComplete) {
		tmpGover = 0;

		int timeElapsed = scoreTime(startTime, endTime);// Timer function

		if (enterLvl1) {
			lvlTrack = 1;
			drawLvl1Cp(tmpCP);
		}
		if (enterLvl2) {
			lvlTrack = 2;
			drawLvl2Cp(tmpCP);
		}
		if (enterLvl3) {
			lvlTrack = 3;
			drawLvl3Cp(tmpCP);
		}
		if (enterLvl4) {
			lvlTrack = 4;
			drawLvl4Cp(tmpCP);
		}
		if (enterLvl5) {
			lvlTrack = 5;
			drawLvl5Cp(tmpCP);
		}
		if (enterLvl6) {
			lvlTrack = 6;
			drawLvl6Cp(tmpCP);
		}
		if (isCheckPointReached[lvlTrack] && !isWritten) {
			counter++;
			cout << "Reaching..." << endl;
			updateTime(timeElapsed, lvlTrack);
		}
		if (tmpCP < 1500) {
			tmpCP++;
		}
		if (tmpCP > 1400) {
			isGameComplete = false;
			if (enterLvl1) enterLvl1 = false;
			if (enterLvl2) enterLvl2 = false;
			if (enterLvl3) enterLvl3 = false;
			if (enterLvl4) enterLvl4 = false;
			if (enterLvl5) enterLvl5 = false;
			if (enterLvl6) enterLvl6 = false;
			isLevelMenu = true;
			tmpCP = 0;
		}

	}
	if (isGameOver) {
		tmpCP = 0;

		
		if (enterLvl1) {
			lvlTrack = 1;
			drawLvl1Gover(tmpGover);
		}
		if (enterLvl2) {
			lvlTrack = 2;
			drawLvl2Gover(tmpGover);
		}
		if (enterLvl3) {
			lvlTrack = 3;
			drawLvl3Gover(tmpGover);
		}
		if (enterLvl4) {
			lvlTrack = 4;
			drawLvl4Gover(tmpGover);
		}
		if (enterLvl5) {
			lvlTrack = 5;
			drawLvl5Gover(tmpGover);
		}
		if (enterLvl6) {
			lvlTrack = 6;
			drawLvl6Gover(tmpGover);
		}
			

		if (tmpGover < 1500) {
			tmpGover++;
		}
		if (tmpGover > 1400) {
			isGameOver = false;
			if (enterLvl1) enterLvl1 = false;
			if (enterLvl2) enterLvl2 = false;
			if (enterLvl3) enterLvl3 = false;
			if (enterLvl4) enterLvl4 = false;
			if (enterLvl5) enterLvl5 = false;
			if (enterLvl6) enterLvl6 = false;
			isLevelMenu = true;
			tmpGover = 0;
		}
	}
	//---------------------Timer logic for game------------------------------------
	if (needTime == 1){
		startTime = time();
		needTime = 2;
	}
	if (isGameComplete || isGameOver){
		if (needTime == 2){
			endTime = time();
			needTime = 3;
		}
	}

	if (!Player.isJumping)
		Player.counter = 0;
}

void iMouseMove(int mx, int my)
{
	
}

void iPassiveMouseMove(int mx, int my)
{
	if (isBackMenu)
		backMenuHover(mx, my);
	else if (isHomeMenu)
		homeMenuMouseHover(mx, my);
	else if (isLevelMenu) {
		lvlMenuMouseHover(mx, my);
	}
}

void iMouse(int button, int state, int mx, int my)
{

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		//Menu
		if (isHomeMenu) {
			homeMenuMouseControls(mx, my);
		}
		else if (isLevelMenu) {
			lvlMenuMouseControls(mx, my);
		}
		else if (isInstructionsMenu) {
			instructionsMenuMouseControls(mx, my);
		}
		else if (isCreditsMenu) {
			creditsMenuMouseControls(mx, my);
		}
		else if (isHallOfFameMenu) {
			hallOfFameMenuMouseControls(mx, my);
		}

		//Levels
		else if (enterLvl1) {
			lvl1MouseControls(mx, my);
			lvlTrack = 1;
		}
		else if (enterLvl2) {
			lvl2MouseControls(mx, my);
			lvlTrack = 2;
		}
		else if (enterLvl3) {
			lvl3MouseControls(mx, my);
			lvlTrack = 3;
		}
		else if (enterLvl4) {
			lvl4MouseControls(mx, my);
			lvlTrack = 4;
		}
		else if (enterLvl5) {
			lvl5MouseControls(mx, my);
			lvlTrack = 5;
		}
		else if (enterLvl6) {
			lvl6MouseControls(mx, my);
			lvlTrack = 6;
		}


		//BackMenu
		else if (isBackMenu) {
			backMenuMouseControls(mx, my, lvlTrack);
		}
		

		cout << mx << " " << my << "\n";
	}


	if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
	{

	}
}

// Special Keys:
// GLUT_KEY_F1, GLUT_KEY_F2, GLUT_KEY_F3, GLUT_KEY_F4, GLUT_KEY_F5, GLUT_KEY_F6, GLUT_KEY_F7, GLUT_KEY_F8, GLUT_KEY_F9, GLUT_KEY_F10, GLUT_KEY_F11, GLUT_KEY_F12, 
// GLUT_KEY_LEFT, GLUT_KEY_UP, GLUT_KEY_RIGHT, GLUT_KEY_DOWN, GLUT_KEY_PAGE UP, GLUT_KEY_PAGE DOWN, GLUT_KEY_HOME, GLUT_KEY_END, GLUT_KEY_INSERT

void fixedUpdate()
{
	if (isKeyPressed(' ') || isSpecialKeyPressed(GLUT_KEY_UP))
	{
			Player.jump();
	}
	if (isKeyPressed('a') || isSpecialKeyPressed(GLUT_KEY_LEFT))
	{
		if (!isControlsInverted) {
			Player.isMovingLeft = true;
			Player.isFacingRight = false;
		}
		else {
			Player.isMovingRight = true;
			Player.isFacingRight = true;
		}
	}

	if (isKeyPressed('d') || isSpecialKeyPressed(GLUT_KEY_RIGHT))
	{
		if (!isControlsInverted) {
			Player.isMovingRight = true;
			Player.isFacingRight = true;
		}
		else {
			Player.isMovingLeft = true;
			Player.isFacingRight = false;
		}
	}

	if (isKeyPressed('s')) {
		// Playing the audio once
		//mciSendString("play ggsong from 0", NULL, 0, NULL);
	}
}


int main()
{
	/*
	// Opening/Loading the audio files
	mciSendString("open \"Audios//background.mp3\" alias bgsong", NULL, 0, NULL);
	mciSendString("open \"Audios//gameover.mp3\" alias ggsong", NULL, 0, NULL);

	// Playing the background audio on repeat
	mciSendString("play bgsong repeat", NULL, 0, NULL);

	// If the use of an audio is finished, close it to free memory
	// mciSendString("close bgsong", NULL, 0, NULL);
	// mciSendString("close ggsong", NULL, 0, NULL);
	*/
	//time
	 startTime = 0;
	 endTime = 0;
	 needTime = 0;//here 0 - false, 1 - true, 2 - used, and 3 - is tmp number dont use for anything; 

	 //Homepage Character animation
	 iSetTimer(30, dummyCharChange);
	 iSetTimer(30, PlayerStateTimer);

	 iSetTimer(1000, updateTimerInGame);

	iInitialize(screen_widhth, screen_height, "PAINFORMERS: Rise Of The Trolls");
	iLoadAllImages();
	initialization();
	///updated see the documentations
	iStart();
	return 0;
}