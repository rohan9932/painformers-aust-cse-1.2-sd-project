#ifndef TRAPS_H
#define TRAPS_H
#include <iostream>

using namespace std;
/*
	'0' for normal spike (default)
	'1' for rotated spike
*/

class Spike {
public:
	int x;
	int y;
	static int height;
	static int collisionDist;
	static int width;
	int imageId;

	Spike(int rotation = 0) {
		if (height == -1 || collisionDist == -1 || width == -1) {
			height = 50;
			width = 100;
			collisionDist = 27;
		}
		if (rotation == 0) {
			loadSpike();
		}
		else {
			loadSpike(rotation);
		}
	}

	void loadSpike() {
		this->imageId = iLoadImage("Images/Traps/spike.png");
	}

	void loadSpike(int rotation) {
		this->imageId = iLoadImage("Images/Traps/spikeRotated.png");
	}
};


//making the imageId, height and width static as they are same for all the instances
int Spike::height = -1;
int Spike::width = -1;
int Spike::collisionDist = -1;


/*
	'0' for bouncerDown(default)
	'1' for bouncerUp
*/

class Bouncer {
public:
	int x;
	int y;
	static int width;
	static int height;
	int imageId;

	Bouncer(int state = 0) {
		if (height == -1 || width == -1) {
			width = 150;
			height = 50;
		}
		if (state == 0) {
			loadBouncer();
		}
		else {
			loadBouncer(1);
		}
	}

	void loadBouncer() {
		this->imageId = iLoadImage("Images/Traps/bouncerDown.png");
	}

	void loadBouncer(int state) {
		this->imageId = iLoadImage("Images/Traps/bouncerUp.png");
	}
};

int Bouncer::height = -1;
int Bouncer::width = -1;


class Portal {
public:
	int x;
	int y;
	static int width;
	static int height;
	static int imageId;
	bool isDestPortalSpawned;

	Portal() {
		if (width == -1 || height == -1 || imageId == -1) {
			width = 40;
			height = 40;
			loadPortal();
		}
	}

	void loadPortal() {
		imageId = iLoadImage("Images/Traps/portal.png");
	}

	Portal teleport(Character& player, int destX, int destY) {
		Portal destP;
		player.x = destX;
		player.y = destY;
		isDestPortalSpawned = true;

		destP.x = destX;
		destP.y = destY;

		return destP;
	}
};

int Portal::width = -1;
int Portal::height = -1;
int Portal::imageId = -1;

class MovingBlock{
public:
	double x;
	double y;
	int direction;// -1 or 1 not usable
	int move;
	bool triger_for_char; // the trigger point where, when the wall reach this position the player will start moving
	float tmpMove = 0;
	float speed = 1;
	void block_playerMove(){
		if (move > tmpMove){
			x -= speed;
			if (triger_for_char){
				Player.x -= speed;
			}
			tmpMove += speed;
		}
	};
};


//=====================Variables===========================//
bool isWellDeployed;
bool isSpikeDeployed;


#endif