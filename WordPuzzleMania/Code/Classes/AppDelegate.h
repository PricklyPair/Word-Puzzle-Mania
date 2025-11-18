#ifndef  _APP_DELEGATE_H_
#define  _APP_DELEGATE_H_

#include "cocos2d.h"

extern int MUSIC;

extern int SELECTED_MODE;
extern int SELECTED_LEVEL;
extern float eDeviceScreenHeight;
extern int LOCK_MODE;

extern int STORE_1;
extern int STORE_2;
extern int STORE_3;
extern int STORE_4;
extern int STORE_5;
extern int STORE_6;
extern int STORE_7;
extern int STORE_8;

extern int STAR_L1;
extern int STAR_L2;
extern int STAR_L3;
extern int STAR_L4;
extern int STAR_L5;
extern int STAR_L6;
extern int STAR_L7;
extern int STAR_L8;

extern int HINT_STORE;
extern int MAX_CATEGORY;

extern unsigned int VocalSound;

extern int ONE_TIME_LOAD;
extern int LOAD_ADD;
extern int LOAD_ADD1;
extern int Temp;
extern int temp_RewardsAds;

/**
@brief    The cocos2d Application.

The reason for implement as private inheritance is to hide some interface call by Director.
*/
class  AppDelegate : private cocos2d::Application
{
public:
    AppDelegate();
    virtual ~AppDelegate();

    virtual void initGLContextAttrs();

    /**
    @brief    Implement Director and Scene init code here.
    @return true    Initialize success, app continue.
    @return false   Initialize failed, app terminate.
    */
    virtual bool applicationDidFinishLaunching();

    /**
    @brief  The function be called when the application enter background
    @param  the pointer of the application
    */
    virtual void applicationDidEnterBackground();

    /**
    @brief  The function be called when the application enter foreground
    @param  the pointer of the application
    */
    virtual void applicationWillEnterForeground();
};

#endif // _APP_DELEGATE_H_

