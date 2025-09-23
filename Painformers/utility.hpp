#ifndef UTILITY_H
#define UTILITY_H
#include<iostream>
#include<vector>
#include<fstream>
#include <cmath>
#include <time.h>
using namespace std;
//=============================Defining Screen Size==============================//
#define screen_widhth 1280
#define screen_height 720

//=============================Global Vars=======================================//
//Checkpoint
int checkpoint;
int lvlTrack;
int soundCP;

bool isHomeMenu = true;
bool isSoundOn = true;
bool isLevelMenu = false;
bool isInstructionsMenu = false;
bool isCreditsMenu = false;
bool isHallOfFameMenu = false;
bool enterLvl1 = false;
bool enterLvl2 = false;
bool enterLvl3 = false;
bool enterLvl4 = false;
bool enterLvl5 = false;
bool enterLvl6 = false;
bool isBackMenu = false;
bool isGameComplete = false;
bool isGameOver = false;
bool isHovered[2] = { false, false };
bool isControlsInverted = false;


//file I/O
vector<bool> isCheckPointReached(7, false);

//Global pages imageID
int backMenu;
int failMenu[2];

//timer
int timer = 0;
int timerImageId;


bool isDPressed = false;//for press and hold function
bool isAPressed = false;//for press and hold function


class Button {
public:
	int x;
	int y;
	int imageId;
};

double euclideanDist(int x1, int y1, int x2, int y2) {
	double dist_sq = pow(x1 - x2, 2) + pow(y1 - y2, 2);
	return sqrt(dist_sq);
}

bool buttonClkCheck(int x1, int y1, int x2, int y2, int mx, int my){
	if (mx >= x1 && mx <= x2 && my >= y1 && my <= y2){
		return true;
	}
	else
		return false;
}

//==========================Back Button Initialize======================//
Button backButton;

//==========================Back Menu Buttons Init======================//
Button yesBtn[2];
Button noBtn[2];

//==========================Utility Load================================//
void loadUtility() {
	//checkpoint
	checkpoint = iLoadImage("Images/checkpoint.png");
	//backbtn
	backButton.x = 100;
	backButton.y = 580;
	backButton.imageId = iLoadImage("Images/Buttons/back_button.png");
	//back menu buttons
	yesBtn[0].x = 320;
	yesBtn[0].y = 250;
	noBtn[0].x = 875;
	noBtn[0].y = 250;
	backMenu = iLoadImage("Images/currentPage/backMenu.jpg");
	yesBtn[0].imageId = iLoadImage("Images/Buttons/yes_Btn.png");
	noBtn[0].imageId = iLoadImage("Images/Buttons/no_Btn.png");
	yesBtn[1].imageId = iLoadImage("Images/Buttons/yes_Hover_Btn.png");
	noBtn[1].imageId = iLoadImage("Images/Buttons/no_Hover_Btn.png");
	//fail menu
	failMenu[0] = iLoadImage("Images/currentPage/game_over_top.jpg");
	failMenu[1] = iLoadImage("Images/currentPage/game_over_bottom.jpg");
	//timer
	timerImageId = iLoadImage("Images/timeElapsed.png");

	//Music files
	mciSendString("open \"Audios//YEETMS.mp3\" alias wellM", NULL, 0, NULL);
	mciSendString("open \"Audios//MarioJumpMS.mp3\" alias bounceM", NULL, 0, NULL);
	mciSendString("open \"Audios//GTAsaCP.mp3\" alias winM", NULL, 0, NULL);

}

//==========================Draw Global Pages==========================//
void drawBackMenu() {
	iShowImage(0, 0, screen_widhth, screen_height, backMenu);
	if (!isHovered[0])
		iShowImage(yesBtn[0].x, yesBtn[0].y, 120, 55, yesBtn[0].imageId);
	else if (isHovered[0])
		iShowImage(yesBtn[0].x, yesBtn[0].y, 120, 55, yesBtn[1].imageId);
	if (!isHovered[1])
		iShowImage(noBtn[0].x, noBtn[0].y, 85, 55, noBtn[0].imageId);
	else if (isHovered[1])
		iShowImage(noBtn[0].x, noBtn[0].y, 85, 55, noBtn[1].imageId);
}


void drawFailMenu(int y) {

	if (y >= 360){
		y = 360;
	}
	iShowImage(0, y-360, 1280, 360, failMenu[1]);//lower image
	iShowImage(0, 720 - y, 1280, 360, failMenu[0]);//upper image
}


//==========================Back Menu Mouse Controls====================//
void backMenuMouseControls(int mx, int my, int lvl) {
	//yesBtn
	bool isYesBtnClicked = buttonClkCheck(320, 250, 440, 305, mx, my);
	bool isNoBtnClicked = buttonClkCheck(875, 250, 960, 305, mx, my);
	if (isYesBtnClicked){
		isLevelMenu = true;
		isBackMenu = false;
		isHovered[0] = false;
		if (lvl == 4) isControlsInverted = false;
	}
	if (isNoBtnClicked) {
		if (lvl == 1)  enterLvl1 = true;
		else if (lvl == 2) enterLvl2 = true;
		else if (lvl == 3) enterLvl3 = true;
		else if (lvl == 4) enterLvl4 = true;
		else if (lvl == 5) enterLvl5 = true;

		isBackMenu = false;
		isHovered[1] = false;
	}
}

//==========================Back Menu Btn Hover logic===================//
void backMenuHover(int mx, int my) {
	if (isBackMenu) {
		isHovered[0] = buttonClkCheck(320, 250, 440, 305, mx, my);
		isHovered[1] = buttonClkCheck(875, 250, 960, 305, mx, my);
	}
}
//==========================Sound utility===============================//
void playGGSound(){
	if (soundCP < 1){
		soundCP++;
		mciSendString("play wellM from 900", NULL, 0, NULL);
	}
}
void playWSound(){
	if (soundCP < 1){
		soundCP++;
		mciSendString("play winM from 500", NULL, 0, NULL);
	}
}
//==========================Timer Logic===================//
int time(){
	time_t now = time(0);
	return now;
}

void updateTimerInGame() {
	timer++;
}

void updateTime(int resultTime, int lvl) {
	int times[6];
	cout << resultTime << endl;
	cout << lvl << endl;
	ifstream fin;
	fin.open("data.txt");
	for (int i = 0; i < 6; i++) {
		fin >> times[i];
	}
	fin.close();
	//cout << "Reading..." << endl;
	for (int i = 0; i < 6; i++) { //for garbage value handling
		if (times[i] < 0) times[i] = 1000;
	}

	if (resultTime < times[lvl - 1]) {
		times[lvl - 1] = resultTime;
	}
	
	ofstream fout;
	fout.open("data.txt", ios::trunc);
	for (int i = 0; i < 6; i++) {
		fout << times[i] << " ";
	}
	fout.flush();
	fout.close();
	//cout << "Writting..." << endl;
}

//======================Draw Timer=====================//
void drawTimer() {
	//Timer
	iSetColor(219, 255, 203);
	char timerStr[5];
	sprintf_s(timerStr, "%d", timer);
	iShowImage(800, 580, 200, 30, timerImageId);
	iText(1020, 587, timerStr, GLUT_BITMAP_TIMES_ROMAN_24);
}

#endif