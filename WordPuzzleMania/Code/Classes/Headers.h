//
//  Headers.h
//  NewGame
//
//  Created by IMobiGames on 8/21/15.
//
//

#ifndef NewGame_Headers_h
#define NewGame_Headers_h

#include "AppDelegate.h"
#include "SimpleAudioEngine.h"

#include "HelloWorldScene.h"
#include "Mode_Screen.h"
#include "Level_Screen.h"
#include "Play_Scene.h"
#include "Play_Scene_2.h"

#include "AdCall_Jni.h"

#include <cstring>


#define RAND_UINT_MAX        0xFFFFFFFF
#define RAND_INT_MAX        0x7FFFFFFF
#define RAND_INT_VAL(a,b)        ((arc4random() % ((b)-(a)+1)) + (a))
#define RAND_FLOAT_VAL(a,b)        (((((float)arc4random()) * ((b)-(a))) / RAND_UINT_MAX) + (a))

#endif
