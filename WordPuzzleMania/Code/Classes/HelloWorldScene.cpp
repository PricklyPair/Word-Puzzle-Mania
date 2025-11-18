#include "Headers.h"

//#include "extensions/GUI/CCScrollView/CCScrollView.h"

USING_NS_CC;

using namespace CocosDenshion;
extern "C"
{
void Java_org_cocos2dx_cpp_AppActivity_scaleView(JNIEnv *env, jobject obj, float adHeight) {
    float scale = 1.0f - adHeight / eDeviceScreenHeight;
    Director::getInstance()->_sceneScale = 1.0f - adHeight / eDeviceScreenHeight;
    Director::getInstance()->getRunningScene()->stopActionByTag(72243);
    Director::getInstance()->getRunningScene()->runAction(
            ScaleTo::create(0.5, 1.0, Director::getInstance()->_sceneScale))->setTag(72243);
}
}
Scene* HelloWorld::createScene()
{
    // 'scene' is an autorelease object
    auto scene = Scene::create();
    
    // 'layer' is an autorelease object
    auto layer = HelloWorld::create();
    
    // add layer as a child to scene
    scene->addChild(layer);
    
    // return the scene
    return scene;
}

// on "init" you need to initialize your instance
bool HelloWorld::init()
{
    //////////////////////////////
    // 1. super init first
    
    if ( !Layer::init() )
    {
        return false;
    }
    
     auto listener = EventListenerKeyboard::create();
       listener->onKeyReleased = CC_CALLBACK_2(HelloWorld::onKeyReleased, this);
       Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
    
    visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    scalefactorx=visibleSize.width/768;
    scalefactory=visibleSize.height/1024;
    
    //==========================================================================//
    
    //==========================================================================//
    
    
    
    BackGround=Sprite::create("Main_BG.png");
    BackGround->setPosition(Vec2(visibleSize.width/2,visibleSize.height/2));
    BackGround->setScaleX(scalefactorx);
    BackGround->setScaleY(scalefactory);
    this->addChild(BackGround);
    
//    bg_particle=ParticleSystemQuad::create("BG_Part.plist");
//    bg_particle->setPosition(Vec2(visibleSize.width/768*(384), visibleSize.height/1024*(512)));
//    bg_particle->setScaleX(scalefactorx);
//    bg_particle->setScaleY(scalefactory);
//    this->addChild(bg_particle);
    
    
    Title_1=Sprite::create("Main_Title.png");
    Title_1->setPosition(Vec2(visibleSize.width/768*(384), visibleSize.height/1024*(650+1024)));
    Title_1->setScaleX(scalefactorx);
    Title_1->setScaleY(scalefactory);
    this->addChild(Title_1,11);
    
    Title_1->runAction(EaseBackInOut::create(MoveTo::create(1.5, Vec2(visibleSize.width/768*(384), visibleSize.height/1024*600))));
    
    Title_1->runAction(RepeatForever::create(Sequence::create(ScaleTo::create(1.0, 1.05*scalefactorx,1.05*scalefactory),
                                                              ScaleTo::create(0.5, 1.0*scalefactorx,1.0*scalefactory),NULL)));
    
    play_btn=Sprite::create("Main_Play.png");
    play_btn->setPosition(Vec2(visibleSize.width/768*(384), visibleSize.height/1024*(250-1024)));
    play_btn->setScaleX(scalefactorx);
    play_btn->setScaleY(scalefactory);
    this->addChild(play_btn,10);
    play_btn->runAction(RepeatForever::create(Sequence::create(ScaleTo::create(1.0, 0.9*scalefactorx,0.9*scalefactory),
                                                               ScaleTo::create(1.0, 1.0*scalefactorx,1.0*scalefactory),NULL)));
    
    More_btn=Sprite::create("More_BTN.png");
    More_btn->setPosition(Vec2(visibleSize.width/768*(700), visibleSize.height/1024*(960)));
    More_btn->setScaleX(scalefactorx);
    More_btn->setScaleY(0.8*scalefactory);
    this->addChild(More_btn,10);
    
    Rate_btn=Sprite::create("Star_BTN.png");
    Rate_btn->setPosition(Vec2(visibleSize.width/768*(580), visibleSize.height/1024*(960)));
    Rate_btn->setScaleX(scalefactorx);
    Rate_btn->setScaleY(0.8*scalefactory);
    this->addChild(Rate_btn,10);
    
    Sound_btn=Sprite::create("Sound_On.png");
    Sound_btn->setPosition(Vec2(visibleSize.width/768*(70), visibleSize.height/1024*(960)));
    Sound_btn->setScaleX(scalefactorx);
    Sound_btn->setScaleY(0.8*scalefactory);
    this->addChild(Sound_btn,10);
  
//    Shop_btn=Sprite::create("Shop_BTN.png");
//    Shop_btn->setPosition(Vec2(visibleSize.width/768*(190), visibleSize.height/1024*(960)));
//    Shop_btn->setScaleX(scalefactorx);
//    Shop_btn->setScaleY(0.8*scalefactory);
//    this->addChild(Shop_btn,10);
    
    
    if (MUSIC==1)
    {
        CocosDenshion::SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
        Sound_btn->setTexture("Sound_On.png");
    }
    else
    {
        CocosDenshion::SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
        Sound_btn->setTexture("Sound_Off.png");
    }
    
    //==========================================================================//
    
    auto touchListener = EventListenerTouchOneByOne::create();
    
    touchListener->onTouchBegan = CC_CALLBACK_2(HelloWorld::onTouchBegan, this);
    touchListener->onTouchEnded = CC_CALLBACK_2(HelloWorld::onTouchEnded, this);
    touchListener->onTouchMoved = CC_CALLBACK_2(HelloWorld::onTouchMoved, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, this);
    
    //==========================================================================//
    
    this->scheduleOnce(schedule_selector(HelloWorld::Load_Title), 1.5f);
    this->schedule(schedule_selector(HelloWorld::Jelly_Effect), 3.0f);
    this->scheduleOnce(schedule_selector(HelloWorld::load_btn), 1.5f);
    
    //==========================================================================//
    
    return true;
}

void HelloWorld::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
        if(keyCode == EventKeyboard::KeyCode::KEY_BACK){

            AdCall_Jni::BackButtonClicked();
        }
}

void HelloWorld::load_btn(float dt)
{
    play_btn->runAction(EaseBackInOut::create(MoveTo::create(1.0, Vec2(visibleSize.width/768*(384), visibleSize.height/1024*250))));
}

void HelloWorld::Load_Title(float dt)
{
    if (MUSIC==1)
    {
       // VocalSound = SimpleAudioEngine::getInstance()->playEffect("Title_Sound.mp3");
    }
}

void HelloWorld::Jelly_Effect(float ft)
{
    Title_1->stopAllActions();
    Title_1->runAction(Sequence::create(ScaleTo::create(0.1, scalefactorx*0.7, scalefactory*1.0),
                                        ScaleTo::create(0.1, scalefactorx*1.0, scalefactory*0.7),
                                        ScaleTo::create(0.1, scalefactorx*0.7, scalefactory*1.0),
                                        ScaleTo::create(0.1, scalefactorx*1.0, scalefactory*0.7),
                                        ScaleTo::create(0.1, scalefactorx*1.0, scalefactory*1.0)
                                        ,NULL));
}

void HelloWorld::sound_method()
{
    if (MUSIC==1)
    {
        CocosDenshion::SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
        Sound_btn->setTexture("Sound_Off.png");
        MUSIC=0;
    }
    else
    {
        CocosDenshion::SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
        Sound_btn->setTexture("Sound_On.png");
        MUSIC=1;
    }
}

bool HelloWorld::onTouchBegan(Touch* touch, Event* event)
{
    touchPoint = touch->getLocationInView();
    touchPoint = Director::getInstance()->convertToGL(touchPoint);
    touchPoint = convertToNodeSpace(touchPoint);
    
    if (play_btn->getBoundingBox().containsPoint(touchPoint))
    {
        if (MUSIC==1)
        {
            SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_1.mp3");
        }
        
        play_btn->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scalefactorx),0.9*(scalefactory)),
                                             ScaleTo::create(0.2, 1.0*(scalefactorx),1.0*(scalefactory)),NULL));
        AdCall_Jni::showSmallBanner();
        auto scene1 = Mode_Screen::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(1.0, scene1));
    }
    
    if (Sound_btn->getBoundingBox().containsPoint(touchPoint))
    {
        if (MUSIC==1)
        {
            SimpleAudioEngine::getInstance()->playEffect("Tap_3.mp3");
        }
        
        Sound_btn->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scalefactorx),0.9*(scalefactory)),
                                              ScaleTo::create(0.2, 1.0*(scalefactorx),0.8*(scalefactory)),NULL));
        
        HelloWorld::sound_method();
    }
//    if (Shop_btn->getBoundingBox().containsPoint(touchPoint))
//    {
//        if (MUSIC==1)
//        {
//            SimpleAudioEngine::getInstance()->playEffect("Tap_3.mp3");
//        }
//        Temp=999;
//
//        Shop_btn->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scalefactorx),0.9*(scalefactory)),
//                                              ScaleTo::create(0.2, 1.0*(scalefactorx),0.8*(scalefactory)),NULL));
//
//        //auto scene1 = Shop_Screen::createScene();
//        //Director::getInstance()->pushScene(scene1);
//
//        //auto scene1 = Shop_Screen::createScene();
//        //Director::getInstance()->replaceScene(TransitionFade::create(1.0, scene1));
//    }
    
    if (More_btn->getBoundingBox().containsPoint(touchPoint))
    {
        if (MUSIC==1)
        {
            SimpleAudioEngine::getInstance()->playEffect("Tap_3.mp3");
        }
        
        More_btn->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scalefactorx),0.9*(scalefactory)),
                                             ScaleTo::create(0.2, 1.0*(scalefactorx),0.8*(scalefactory)),NULL));
        
        AdCall_Jni::MoreGame();
        
    }
    
    if (Rate_btn->getBoundingBox().containsPoint(touchPoint))
    {
        if (MUSIC==1)
        {
            SimpleAudioEngine::getInstance()->playEffect("Tap_3.mp3");
        }
        
        Rate_btn->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scalefactorx),0.9*(scalefactory)),
                                             ScaleTo::create(0.2, 1.0*(scalefactorx),0.8*(scalefactory)),NULL));
        
        AdCall_Jni::RateGame();
    }
    
    return true;
}

void HelloWorld::onTouchMoved(Touch* touch, Event* event)
{
    touchPoint = touch->getLocationInView();
    touchPoint = Director::getInstance()->convertToGL(touchPoint);
    touchPoint = convertToNodeSpace(touchPoint);
    
}

void HelloWorld::onTouchEnded(Touch* touch, Event* event)
{
    touchPoint = touch->getLocationInView();
    touchPoint = Director::getInstance()->convertToGL(touchPoint);
    touchPoint = convertToNodeSpace(touchPoint);
    
    CCLOG("x==>%f,y==>%f",touchPoint.x,touchPoint.y);
    
}

void HelloWorld::menuCloseCallback(Ref* pSender)
{
    Director::getInstance()->end();
    
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    exit(0);
#endif
}
