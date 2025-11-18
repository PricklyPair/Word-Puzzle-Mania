

#ifndef Mode_Screen_h
#define Mode_Screen_h

#include "cocos2d.h"

class Mode_Screen : public cocos2d::Layer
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
    int Total_CAT[20];
    int MAX_CATE_ARE;
    
    int SOUND_ARE;
    
    ValueMap MAIN_PLIST;
    ValueMap Name_P1;
    ValueMap Name_P2;
    ValueVector MODE_A1;
    
    
    
    std::vector<std::string> Mode_Name;
    
    cocos2d::Sprite *BG;
    cocos2d::Label *Lbl_lvl;
    cocos2d::Sprite *Mode_Frame;
    
    cocos2d::ui::ScrollView *Main_SCView;
    cocos2d::ui::Button *Home_Btn;
    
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
    CREATE_FUNC(Mode_Screen);
};


#endif /* Mode_Screen_hpp */
