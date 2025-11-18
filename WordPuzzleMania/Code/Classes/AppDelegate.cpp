#include "Headers.h"

USING_NS_CC;

using namespace CocosDenshion;

int MUSIC=1;

int SELECTED_LEVEL=1;
int SELECTED_MODE=1;
float eDeviceScreenHeight;
int LOCK_MODE=1;
int ONE_TIME_LOAD=0;
int temp_RewardsAds=0;
int STORE_1=1;
int STORE_2=1;
int STORE_3=1;
int STORE_4=1;
int STORE_5=1;
int STORE_6=1;
int STORE_7=1;
int STORE_8=1;

int STAR_L1=0;
int STAR_L2=0;
int STAR_L3=0;
int STAR_L4=0;
int STAR_L5=0;
int STAR_L6=0;
int STAR_L7=0;
int STAR_L8=0;

int MAX_CATEGORY;
int HINT_STORE=20;
int LOAD_ADD=0;
int LOAD_ADD1=0;
int Temp=0;
unsigned int VocalSound;

static cocos2d::Size designResolutionSize = cocos2d::Size(768, 1024);


AppDelegate::AppDelegate()
{
    
}

AppDelegate::~AppDelegate()
{
    
}

//if you want a different context,just modify the value of glContextAttrs
//it will takes effect on all platforms
void AppDelegate::initGLContextAttrs()
{
    //set OpenGL context attributions,now can only set six attributions:
    //red,green,blue,alpha,depth,stencil
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8};
    
    GLView::setGLContextAttrs(glContextAttrs);
}

// If you want to use packages manager to install more packages,
// don't modify or remove this function
static int register_all_packages()
{
    return 0; //flag for packages manager
}

bool AppDelegate::applicationDidFinishLaunching() {
    // initialize director
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();
    if(!glview) {
        glview = GLViewImpl::create("My Game");
        director->setOpenGLView(glview);
    }
    eDeviceScreenHeight = director->getWinSize().height;
    // turn on display FPS
    director->setDisplayStats(false);
    
    // set FPS. the default value is 1.0/60 if you don't call this
    director->setAnimationInterval(1.0 / 60);
    
    // set design size with fixed width
    Director::getInstance()->getOpenGLView()->setDesignResolutionSize(768, 1024, ResolutionPolicy::FIXED_HEIGHT);
    
    //
    //    if(Director::getInstance()->getVisibleSize().width >= 600 && Director::getInstance()->getVisibleSize().width <= 800)
    //    {
    //        director->setContentScaleFactor(MIN(largeResolutionSize.height/designResolutionSize.height, largeResolutionSize.width/designResolutionSize.width));
    //    }
    //
    //    else if(Director::getInstance()->getVisibleSize().width >= 950 && Director::getInstance()->getVisibleSize().width <= 1100)
    //    {
    //         director->setContentScaleFactor(MIN(mediumResolutionSize.height/designResolutionSize.height, mediumResolutionSize.width/designResolutionSize.width));
    //    }
    //
    //    else if(Director::getInstance()->getVisibleSize().width >= 825 && Director::getInstance()->getVisibleSize().width <= 925)
    //    {
    //        director->setContentScaleFactor(MIN(smallResolutionSize.height/designResolutionSize.height, smallResolutionSize.width/designResolutionSize.width));
    //    }
    
    ONE_TIME_LOAD= cocos2d::UserDefault::getInstance()->getIntegerForKey("ONE_TIME_LOAD_KEY");
    
    if (ONE_TIME_LOAD==0)
    {
        ONE_TIME_LOAD=1;
        cocos2d::UserDefault::getInstance()->setIntegerForKey("ONE_TIME_LOAD_KEY", ONE_TIME_LOAD);
        cocos2d::UserDefault::getInstance()->flush();
        
        cocos2d::UserDefault::getInstance()->setIntegerForKey("HINT_STORE_KEY", HINT_STORE);
        cocos2d::UserDefault::getInstance()->flush();
        
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_1_KEY", STORE_1);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_2_KEY", STORE_2);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_3_KEY", STORE_3);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_4_KEY", STORE_4);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_5_KEY", STORE_5);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_6_KEY", STORE_6);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_7_KEY", STORE_7);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_8_KEY", STORE_8);
        cocos2d::UserDefault::getInstance()->flush();
        
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L1_KEY", STAR_L1);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L2_KEY", STAR_L2);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L3_KEY", STAR_L3);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L4_KEY", STAR_L4);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L5_KEY", STAR_L5);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L6_KEY", STAR_L6);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L7_KEY", STAR_L7);
        cocos2d::UserDefault::getInstance()->flush();
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L8_KEY", STAR_L8);
        cocos2d::UserDefault::getInstance()->flush();
    }
    
    HINT_STORE = cocos2d::UserDefault::getInstance()->getIntegerForKey("HINT_STORE_KEY");
    
    STORE_1 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_1_KEY");
    STORE_2 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_2_KEY");
    STORE_3 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_3_KEY");
    STORE_4 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_4_KEY");
    STORE_5 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_5_KEY");
    STORE_6 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_6_KEY");
    STORE_7 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_7_KEY");
    STORE_8 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STORE_8_KEY");
    
    STAR_L1 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L1_KEY");
    STAR_L2 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L2_KEY");
    STAR_L3 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L3_KEY");
    STAR_L4 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L4_KEY");
    STAR_L5 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L5_KEY");
    STAR_L6 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L6_KEY");
    STAR_L7 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L7_KEY");
    STAR_L8 = cocos2d::UserDefault::getInstance()->getIntegerForKey("STAR_L8_KEY");
    
    register_all_packages();
    
    if (MUSIC==1)
    {
        CocosDenshion::SimpleAudioEngine::getInstance()->playBackgroundMusic("BG.mp3", true);
    }
    
    
    
    
    
    
    
    // create a scene. it's an autorelease object
    auto scene = HelloWorld::createScene();
    
    // run
    director->runWithScene(scene);
    
    return true;
}

void AppDelegate::applicationDidEnterBackground()
{
    Director::getInstance()->stopAnimation();
    
    if(MUSIC==1)
    {
        CocosDenshion::SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
        CocosDenshion::SimpleAudioEngine::getInstance()->pauseAllEffects();
    }
}
void AppDelegate::applicationWillEnterForeground()
{
    Director::getInstance()->startAnimation();
    
    if(MUSIC==1)
    {
        CocosDenshion::SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
        CocosDenshion::SimpleAudioEngine::getInstance()->resumeAllEffects();
    }
}

