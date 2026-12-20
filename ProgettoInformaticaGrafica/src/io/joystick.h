#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <GLFW/glfw3.h>

class Joystick {
public:
	// buttons (indices for buttonState)			//		PS		|		XBOX
	static constexpr int BTN_LEFT = 0;				//	Square		|	X
	static constexpr int BTN_DOWN = 1;				//	X			|	A
	static constexpr int BTN_RIGHT = 2;				//	Circle		|	B
	static constexpr int BTN_UP = 3;				//	Triangle	|	Y
	static constexpr int SHOULDER_LEFT = 4;			//	L1			|	LB
	static constexpr int SHOULDER_RIGHT = 5;		//	R1			|	RB
	static constexpr int TRIGGER_LEFT = 6;			//	L2			|	LT
	static constexpr int TRIGGER_RIGHT = 7;			//	R2			|	RT
	static constexpr int SELECT = 8;				//	Share		|	Address
	static constexpr int START = 9;					//	Options		|	Menu
	static constexpr int LEFT_STICK = 10;			//	L3			|	LS
	static constexpr int RIGHT_STICK = 11;			//	R3			|	RS
	static constexpr int HOME = 12;					//	Home		|	Home
	static constexpr int CLICK = 13;				//	Touch pad	|	n/a
	static constexpr int DPAD_UP = 14;				//	Dpad up		|	Dpad up
	static constexpr int DPAD_RIGHT = 15;			//	Dpad right	|	Dpad right
	static constexpr int DPAD_DOWN = 16;			//	Dpad down	|	Dpad down
	static constexpr int DPAD_LEFT = 17;			//	Dpad left	|	Dpad left

	// axes (indices for axesState)
	static constexpr int AXES_LEFT_STICK_X = 0;
	static constexpr int AXES_LEFT_STICK_Y = 1;
	static constexpr int AXES_RIGHT_STICK_X = 2;
	static constexpr int AXES_RIGHT_STICK_Y = 3;
	static constexpr int AXES_LEFT_TRIGGER = 4;
	static constexpr int AXES_RIGHT_TRIGGER = 5;

	Joystick(int i);
	void update();

	float axesState(int axis);
	unsigned char buttonState(int button);

	int getAxesCount();
	int getButtonCount();

	bool isPresent();
	const char* getName();

	static int getId(int i);

private:
	int present;

	int id;
	const char* name;
	int axesCount;
	const float* axes;
	int buttonCount;
	const unsigned char* buttons;
};

#endif