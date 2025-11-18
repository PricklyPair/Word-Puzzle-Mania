

#ifndef Level_Screen_h
#define Level_Screen_h

#include "cocos2d.h"

class Level_Screen : public cocos2d::Layer
{
public:
    // Method 'init' in cocos2d-x returns bool, instead of 'id' in cocos2d-iphone (an object pointer)
    virtual bool init();
    
    // there's no 'id' in cpp, so we recommend to return the class instance pointer
    
    static cocos2d::Scene* createScene();
    
    cocos2d::Point locationPoint;
    cocos2d::Size visibleSize;
    
    float scalefactorx;
    float scalefactory;
    int MAX_CATE_ARE;
    
    int SOUND_ARE;
    
    cocos2d::Sprite *BG;
    cocos2d::Label *Lbl_lvl;
    cocos2d::Sprite *Mode_Frame;
    
    ui::Button *Home_Btn;
    
    cocos2d::ui::ScrollView *Main_SCView;
    
    std::string Lvl_Name;
    
    ValueMap Data_P1;
    ValueMap Data_P2;
    ValueMap Data_P3;
    ValueVector Mode_A1;
    
    void T_P();
    void T_R(float dt);
    
    cocos2d::ParticleSystemQuad *Particals;
    
    void Home_Method();
    
    void Go_Level();
    void onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event);
    virtual bool onTouchBegan(cocos2d::Touch*, cocos2d::Event*);
    virtual void onTouchEnded(cocos2d::Touch*, cocos2d::Event*);
    virtual void onTouchMoved(cocos2d::Touch*, cocos2d::Event*);
    
private:
    cocos2d::Label* labelTouchInfo;
    
    // a selector callback
    void menuCloseCallback(cocos2d::Ref* pSender);
    
    // implement the "static create()" method manually
    CREATE_FUNC(Level_Screen);
};


#endif /* Level_Screen_hpp */
