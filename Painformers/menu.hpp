#ifndef MENU_H
#define MENU_H
#include<iostream>
#include<fstream>
#include<string>
#include "utility.hpp"
#include "level1.hpp"
#include "level2.hpp"
#include "level3.hpp"
#include "level4.hpp"
#include "level5.hpp"
#include "level6.hpp"
using namespace std;


//===============================Variables=================================

//------Home Menu--------
int homeMenuPage;

//buttons
Button funcButtons[4];
Button soundButtons[2];

//charAnimation
int runningForwardAnimation[6];
int runningBackwardAnimation[6];
int state = 0;

//------Level Choose---------
int levelMenuPage;
Button lvlBtns[6];

//------Instructions---------
int instructionsMenuPage;

//------Credits-------
int creditsMenuPage;

//------Hall Of Fame----
int hallOfFamePage;

vector<int> minFinishingTime(6);


bool isHomeMenuBtnHovered[3] = { false, false, false };
bool isLevelBtnHovered[6] = { false, false, false, false, false, false };
//=============================BGM_Function=============================//
void updateBackgroundMusic(bool isSoundOn){
	if (isSoundOn) {
		mciSendString("play bgsong repeat", NULL, 0, NULL);
	}
	else {
		mciSendString("stop bgsong", NULL, 0, NULL);
	}
}


//====================================Load Resources===========================//

void menuLoad() {
	//load char animation in main menu--------Also used in levels (basic left & right movement)//
	for (int i = 0; i < 6; i++) {
		char text[100];
		sprintf_s(text, "Images/Character/Running/Forward/forward%d.png", (i + 1));
		runningForwardAnimation[i] = iLoadImage(text);
	}
	for (int i = 0; i < 6; i++) {
		char text[100];
		sprintf_s(text, "Images/Character/Running/Backward/Backward%d.png", (i + 1));
		runningBackwardAnimation[i] = iLoadImage(text);
	}

	//=========HomeMenu==========//
	homeMenuPage = iLoadImage("Images/currentPage/home.jpg");
	funcButtons[0].imageId = iLoadImage("Images/Buttons/play.png");
	funcButtons[1].imageId = iLoadImage("Images/Buttons/instructions.png");
	funcButtons[2].imageId = iLoadImage("Images/Buttons/credits.png");
	funcButtons[3].imageId = iLoadImage("Images/Buttons/hallOfFame.png");
	soundButtons[0].imageId = iLoadImage("Images/Buttons/sound_on.png");
	soundButtons[1].imageId = iLoadImage("Images/Buttons/sound_off.png");
	//Loading the audio files
	mciSendString("open \"Audios//gameover.mp3\" alias ggsong", NULL, 0, NULL);
	mciSendString("open \"Audios//retro.mp3\" alias bgsong", NULL, 0, NULL);
	updateBackgroundMusic(isSoundOn);

	//=========LevelMenu=========//
	levelMenuPage = iLoadImage("Images/currentPage/levels.jpg");
	for (int i = 0; i < 6; i++) {
		char text[100];
		sprintf_s(text, "Images/Buttons/lvl_%d.png", (i + 1));
		lvlBtns[i].imageId = iLoadImage(text);
	}

	//=========Instructions======//
	instructionsMenuPage = iLoadImage("Images/currentPage/instructions.jpg");

	//=========Credits===========//
	creditsMenuPage = iLoadImage("Images/currentPage/credits.jpg");

	//=========Hall Of Fame=======//
	hallOfFamePage = iLoadImage("Images/currentPage/hallOfFame.jpg");
}



//==============File reading Functionality for Hall Of Fame Menu==================//
vector<int> fileRead() {
	vector<int> finishingTime(6);
	ifstream fin;
	fin.open("data.txt");
	for (int i = 0; i < 6; i++) {
		fin >> finishingTime[i];
	}
	fin.close();
	return finishingTime;
}


//===================================Initialize================================//
void homeMenuInitialize() {
	//buttons
	//sound on off
	for (int i = 0; i < 2; i++) {
		soundButtons[i].x = 1070;
		soundButtons[i].y = 110;
	}
	//functional btns
	int funcBtnY = 20;
	for (int i = 3; i >= 0; i--) {
		funcButtons[i].x = 500;
		funcButtons[i].y = funcBtnY;
		funcBtnY += 80;
	}


}


void levelMenuInitialize() {
	//levels
	int lvlBtnX = 675;
	int lvlBtnY = 300;
	for (int i = 0; i < 6; i += 2) {
		lvlBtns[i].x = lvlBtnX;
		lvlBtns[i].y = lvlBtnY;

		lvlBtns[i + 1].x = lvlBtnX + 180;
		lvlBtns[i + 1].y = lvlBtnY;

		//update y
		lvlBtnY -= 120;
	}
}


void hallOfFameMenuInitialize() {
	minFinishingTime = fileRead();
	//for (int i = 0; i < 6; i++) cout << minFinishingTime[i] << " "; -> so we got the values successfully
	//now need to print these values;
}



//===================================Mouse Controls==================================//

void homeMenuMouseControls(int mx, int my) {
	//funcButtons
	for (int i = 0; i <= 3; i++){
		int btn_x1 = 650;
		int btn_x2 = 845;
		int btn_y1 = 160;
		int btn_y2 = 215;
		bool menuBtnClicked = buttonClkCheck(btn_x1, btn_y1 + 80 * i, btn_x2, btn_y2 + 80 * i, mx, my);
		if (menuBtnClicked){
			isHomeMenu = false;
			if (i == 0) {
				isHallOfFameMenu = true;
				hallOfFameMenuInitialize();
			}
			if (i == 1) {
				isCreditsMenu = true;
			}
			if (i == 2) {
				isInstructionsMenu = true;
			}
			if (i == 3) {
				isLevelMenu = true;
				levelMenuInitialize();
			}
		}
	}

	//sound on-off
	bool isSoundBtnClicked = buttonClkCheck(1070, 110, 1150, 165, mx, my);
	if (isSoundBtnClicked){
		isSoundOn = !isSoundOn;
		updateBackgroundMusic(isSoundOn);
	}
}


void lvlMenuMouseControls(int mx, int my) {
	//backBtn
	bool isbackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isbackbtnClicked) {
		isLevelMenu = false;
		isHomeMenu = true;
	}

	//checks for each lvl isLevelBtnClicked
	//lvl is refered by idx+1
	bool isLevelBtnClicked[6];
	for (int i = 0; i < 6; i++) {
		isLevelBtnClicked[i] = buttonClkCheck(lvlBtns[i].x + 95, lvlBtns[i].y + 50, lvlBtns[i].x + 205, lvlBtns[i].y + 130, mx, my);
	}

	//-----------level 1-------------------//
	if (isLevelBtnClicked[0]) {
		isLevelMenu = false;
		enterLvl1 = true;
		lvl1Initialize();
	}
	//-----------level 2-------------------//
	else if (isLevelBtnClicked[1]) {
		isLevelMenu = false;
		enterLvl2 = true;
		lvl2Initialize();
	}
	//----------level 3-------------------//
	else if (isLevelBtnClicked[2]) {
		isLevelMenu = false;
		enterLvl3 = true;
		lvl3Initialize();
	}
	//----------level 4-------------------//
	else if (isLevelBtnClicked[3]) {
		isLevelMenu = false;
		enterLvl4 = true;
		lvl4Initialize();
	}
	//----------level 5-------------------//
	else if (isLevelBtnClicked[4]) {
		isLevelMenu = false;
		enterLvl5 = true;
		lvl5Initialize();
	}
	//----------level 6-------------------//
	else if (isLevelBtnClicked[5]) {
		isLevelMenu = false;
		enterLvl6 = true;
		lvl6Initialize();
	}
}


void instructionsMenuMouseControls(int mx, int my) {
	//backBtn
	bool isBackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isBackbtnClicked) {
		isInstructionsMenu = false;
		isHomeMenu = true;
	}
}


void creditsMenuMouseControls(int mx, int my) {
	//backBtn
	bool isbackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isbackbtnClicked) {
		isCreditsMenu = false;
		isHomeMenu = true;
	}
}

void hallOfFameMenuMouseControls(int mx, int my) {
	//backBtn
	bool isbackbtnClicked = buttonClkCheck(backButton.x + 10, backButton.y + 20, backButton.x + 90, backButton.y + 75, mx, my);
	if (isbackbtnClicked) {
		isHallOfFameMenu = false;
		minFinishingTime.assign(0, 6); //clears and reinitializes with 0 to get clear value next time
		isHomeMenu = true;  
	}
}


//==================================Mouse hover animations=====================//
void homeMenuMouseHover(int mx, int my) {
	//funcButtons
	for (int i = 0; i <= 3; i++){
		int btn_x1 = 650;
		int btn_x2 = 845;
		int btn_y1 = 160;
		int btn_y2 = 215;
		isHomeMenuBtnHovered[3 - i] = buttonClkCheck(btn_x1, btn_y1 + 80 * i, btn_x2, btn_y2 + 80 * i, mx, my);
	}
}

void lvlMenuMouseHover(int mx, int my) {
	//checks for each button
	//lvl is refered by idx+1
	for (int i = 0; i < 6; i++) {
		isLevelBtnHovered[i] = buttonClkCheck(lvlBtns[i].x+95, lvlBtns[i].y+50, lvlBtns[i].x + 205, lvlBtns[i].y + 130, mx, my);
	}
}


//==================================Character Animation=======================//

void dummyCharChange() {
	if (state > 4) state = 0;
	else state++;
}




//===================================Draw==================================//

void drawHomeMenu() {
	iShowImage(0, 0, screen_widhth, screen_height, homeMenuPage);

	//dummy character animation
	iShowImage(120, 100, 350, 350, runningForwardAnimation[state]);

	//buttons
	if (isSoundOn) {
		iShowImage(soundButtons[0].x, soundButtons[0].y, 80, 55, soundButtons[0].imageId);
	}
	else {
		iShowImage(soundButtons[1].x, soundButtons[1].y, 80, 55, soundButtons[1].imageId);
	}

	for (int i = 3; i >= 0; i--) {
		if (!isHomeMenuBtnHovered[i])
			iShowImage(funcButtons[i].x, funcButtons[i].y, 500, 300, funcButtons[i].imageId);
		else
			iShowImage(funcButtons[i].x - 10, funcButtons[i].y - 10, 500 + 20, 300 + 20, funcButtons[i].imageId);
	}
}


void drawLvlMenu() {
	iShowImage(0, 0, screen_widhth, screen_height, levelMenuPage);
	//backBtn 
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	//dummy charrunning
	iShowImage(120, 100, 350, 350, runningForwardAnimation[state]);

	//Show levels
	for (int i = 0; i < 6; i++) {
		if (!isLevelBtnHovered[i])
			iShowImage(lvlBtns[i].x, lvlBtns[i].y, 300, 180, lvlBtns[i].imageId);
		else
			iShowImage(lvlBtns[i].x - 10, lvlBtns[i].y - 10, 300 + 20, 180 + 20, lvlBtns[i].imageId);
	}
}


void drawInstructionsMenu() {
	iShowImage(0, 0, screen_widhth, screen_height, instructionsMenuPage);
	//backBtn 
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);
}


void drawCreditsMenu() {
	iShowImage(0, 0, screen_widhth, screen_height, creditsMenuPage);
	//backBtn 
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);
}

void drawHallOfFameMenu() {
	iShowImage(0, 0, screen_widhth, screen_height, hallOfFamePage);
	//backBtn
	iShowImage(backButton.x, backButton.y, 100, 100, backButton.imageId);

	iSetColor(219, 255, 203);
	//left side
	int leftX = 460;
	int leftYSt = 288;
	for (int i = 0; i < 3; i++) {
		char minTime[5];
		sprintf_s(minTime, "%d", minFinishingTime[i]);
		iText(leftX, leftYSt - (68 * i), minTime, GLUT_BITMAP_TIMES_ROMAN_24);
	}

	//right side
	int rightX = 930;
	int rightYSt = 288;
	for (int i = 3; i < 6; i++) {
		char minTime[5];
		sprintf_s(minTime, "%d", minFinishingTime[i]);
		iText(rightX, rightYSt - (68 * (i-3)), minTime, GLUT_BITMAP_TIMES_ROMAN_24);
	}
}


#endif