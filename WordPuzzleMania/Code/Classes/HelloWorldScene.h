#ifndef __HELLOWORLD_SCENE_H__
#define __HELLOWORLD_SCENE_H__

#include "cocos2d.h"
#include "ui/CocosGUI.h"

using namespace cocos2d;

class HelloWorld : public cocos2d::Layer
{
public:
    
    static cocos2d::Scene* createScene();
    
    cocos2d::Point touchPoint;
    cocos2d::Size visibleSize;
    
    float scalefactorx;
    float scalefactory;
    
    //cocos2d::Director::getInstance()->purgeCachedData();
    
    virtual bool init();
    
    int int_Next;
    int int_Prev;
    
    //=========== Sprites ===========//
    
    cocos2d::Sprite *BackGround;
    cocos2d::Sprite *Title_1;
    
    //=========== Buttons ===========//
    
    cocos2d::Sprite *play_btn;
    cocos2d::Sprite *Sound_btn;
    cocos2d::Sprite *More_btn;
    cocos2d::Sprite *Rate_btn;
    cocos2d::Sprite *Shop_btn;
    
    int SOUND_TMP;
    
    void Jelly_Effect(float ft);
    void Load_Title(float dt);
    
    //=========== Particals ===========//
    
    cocos2d::ParticleSystemQuad *Particals;
    cocos2d::ParticleSystemQuad *bg_particle;
    
    //=========== Methods ===========//
    
    void play_method();
    void sound_method();
    
    void load_btn(float dt);
    
    void onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event);
    virtual bool onTouchBegan(cocos2d::Touch*, cocos2d::Event*);
    virtual void onTouchEnded(cocos2d::Touch*, cocos2d::Event*);
    virtual void onTouchMoved(cocos2d::Touch*, cocos2d::Event*);
    //virtual void onTouchCancelled(cocos2d::Touch*, cocos2d::Event*);
    
private:
    cocos2d::Label* labelTouchInfo;
    
    // a selector callback
    void menuCloseCallback(cocos2d::Ref* pSender);
    
    // implement the "static create()" method manually
    CREATE_FUNC(HelloWorld);
};

#endif // __HELLOWORLD_SCENE_H__
