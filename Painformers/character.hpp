#ifndef	CHARACTER_H
#define CHARACTER_H

const int playerSize = 30;

//====================================This is our player class================================
class Character {
public:
	int x;
	float y; //for tracking character position
	int runFrame; //frame idx
	int counter;
	bool isFacingRight;
	bool isMovingRight;
	bool isMovingLeft;

	bool isJumping;
	float vy;         //jump speed-init [for smoothness in animation]
	float gravity; // Smoother gravity [for smoothness in animation]

	// Images
	int runForwardImages[6];
	int runBackwardImages[6];
	int jumpForwardImage, jumpBackwardImage;
	int standForwardImage, standBackwardImage;

	Character() {
		this->x = 0;
		this->y = 0;
		this->counter = 0;
		this->runFrame = 0;
		this->isFacingRight = true;
		this->isMovingRight = true;
		this->isMovingLeft = false;
		this->isJumping = false;
		this->vy = 0;
		this->gravity = -0.5;
	}


	void runRight() {
		this->x += 3; // Smoother movement
	}

	void runLeft() {//run in the left method
		this->x -= 3;
	}

	void jump() {//jump method 
		if (!isJumping) {
			this->isJumping = true;
			this->vy = 7;//jump speed
		}
		if (counter < 1){
			mciSendString("play bounceM from 500", NULL, 0, NULL);
			cout << "called" << endl;
			counter++;
		}
	}
	void jump(int speed) {//jump method 
		if (!isJumping) {
			this->isJumping = true;
			this->vy = speed;//jump speed
		}
		if (counter < 1){
			mciSendString("play bounceM from 500", NULL, 0, NULL);
			cout << "called" << endl;
			counter++;
		}
	}
	
	void updateJump(int groundY) {//jump and land method which is trigered by jump() function
		if (this->isJumping) {
			this->y += this->vy;
			this->vy += this->gravity;
			 
			if (this->y <= groundY) {
				this->y = groundY;
				this->isJumping = false;
				this->vy = 0;
			}
		}
	}
};



//initializing character
Character Player;



//===================================Load Character================================//
void loadCharacter() {
	for (int i = 0; i < 6; i++) {
		char path[100];
		sprintf_s(path, "Images/Character/Running/Forward/forward%d.png", i + 1);
		Player.runForwardImages[i] = iLoadImage(path);
	}

	for (int i = 0; i < 6; i++) {
		char path[100];
		sprintf_s(path, "Images/Character/Running/Backward/Backward%d.png", i + 1);
		Player.runBackwardImages[i] = iLoadImage(path);
	}

	Player.jumpForwardImage = iLoadImage("Images/Character/Jump/ForwardJump1.png");
	Player.jumpBackwardImage = iLoadImage("Images/Character/Jump/BackwardJump1.png");
	Player.standForwardImage = iLoadImage("Images/Character/Stand/standingForward.png");
	Player.standBackwardImage = iLoadImage("Images/Character/Stand/standingBackward.png");
}



//================================Character Animation===============================//
void playerMovements() {
	//movement animation
	if (Player.isJumping) {
		if (Player.isFacingRight)
			iShowImage(Player.x, Player.y, playerSize, playerSize, Player.jumpForwardImage);
		else //facing left
			iShowImage(Player.x, Player.y, playerSize, playerSize, Player.jumpBackwardImage);
	}
	else if (Player.isMovingRight) {
		iShowImage(Player.x, Player.y, playerSize, playerSize, Player.runForwardImages[Player.runFrame]);
	}
	else if (Player.isMovingLeft) {
		iShowImage(Player.x, Player.y, playerSize, playerSize, Player.runBackwardImages[Player.runFrame]);
	}
	else { //standing still
		if (Player.isFacingRight)
			iShowImage(Player.x, Player.y, playerSize, playerSize, Player.standForwardImage);
		else
			iShowImage(Player.x, Player.y, playerSize, playerSize, Player.standBackwardImage);
	}
}

#endif