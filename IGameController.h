#pragma once

class IGameController {
public:
    enum class Button {
        A, B, X, Y,
        LB, RB,
        Start, Back,
        DpadUp, DpadDown, DpadLeft, DpadRight
    };

    enum class Axis {
        LeftX, LeftY,
        RightX, RightY,
        LeftTrigger, RightTrigger
    };

    virtual ~IGameController() = default;

    virtual bool  IsPressed(Button b) const = 0;
    virtual float GetAxis(Axis a) const = 0;
    virtual void mapAxis(Axis a,int i) =0;
virtual void mapButton(Button b,int i)=0;
	virtual void Update()=0;
    // ...
};
