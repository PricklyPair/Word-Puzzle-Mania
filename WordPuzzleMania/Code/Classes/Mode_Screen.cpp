#include "Headers.h"

using namespace cocos2d;
using namespace CocosDenshion;

USING_NS_CC;

Scene* Mode_Screen::createScene()
{
    Scene *scene = Scene::create();
    Mode_Screen *layer = Mode_Screen::create();
    scene->addChild(layer);
    return scene;
}

bool Mode_Screen::init()
{
    if ( !Layer::init() )
    {
        return false;
    }
    
    auto listener = EventListenerKeyboard::create();
    listener->onKeyReleased = CC_CALLBACK_2(Mode_Screen::onKeyReleased, this);
    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
    

    SOUND_ARE=0;
    
    //============================================================//
   
    visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    scalefactorx=visibleSize.width/768;
    scalefactory=visibleSize.height/1024;
    
    MAIN_PLIST = FileUtils::getInstance()->getValueMapFromFile("Game_Data.plist");
    MODE_A1 = MAIN_PLIST.at("Modes").asValueVector();
    MAX_CATE_ARE = (int)MODE_A1.size();
    
    Name_P1 = MAIN_PLIST.at("Level_1").asValueMap();
    
    
    for (int i=0; i<MAX_CATE_ARE; i++)
    {
        Name_P2 = Name_P1.at(StringUtils::format("Sub_level_%d",i+1)).asValueMap();
        Total_CAT[i] = (int)Name_P2.size();
        
        Mode_Name.push_back(MODE_A1.at(i).asString());
    }
    
    //============================================================//
    
    BG=Sprite::create("PlayScene_BG.png");
    BG->setPosition(Vec2(visibleSize.width/2,visibleSize.height/2));
    BG->setScale(scalefactorx,scalefactory);
    this->addChild(BG);
    
    Mode_Frame=Sprite::create("Mode_Frame.png");
    Mode_Frame->setPosition(Vec2(visibleSize.width/768*(384),visibleSize.height/1024*(500)));
    Mode_Frame->setScale(scalefactorx,scalefactory);
    this->addChild(Mode_Frame);
    
//    Particals=ParticleSystemQuad::create("Bubble_BG_Part.plist");
//    Particals->setPosition(Vec2(visibleSize.width/768*384, visibleSize.height/1024*512));
//    Particals->setScaleX(scalefactorx);
//    Particals->setScaleY(scalefactory);
//    this->addChild(Particals);
    
#pragma mark - --------- Scroll Main
    
    Main_SCView = cocos2d::ui::ScrollView::create();
    Main_SCView->setAnchorPoint(Vec2(0.5,0.5));
    Main_SCView->setContentSize(Size(visibleSize.width/768*(650), visibleSize.height/1024*(780)));
    Main_SCView->setPosition(Vec2(visibleSize.width/768*(384), visibleSize.height/1024*(506)));
    Main_SCView->setDirection(cocos2d::ui::ScrollView::Direction::VERTICAL);
    Main_SCView->setBounceEnabled(true);
    Main_SCView->setTouchEnabled(true);
    Main_SCView->setScrollBarEnabled(false);
    Main_SCView->setInnerContainerSize(Size(visibleSize.width/768*(600), visibleSize.height/1024*(150*MAX_CATE_ARE)));
    Main_SCView->setInnerContainerPosition(Vec2(visibleSize.width/768*(0), visibleSize.height/1024*(0)));
    Main_SCView->scrollToTop(4.0, true);
    this->addChild(Main_SCView,3);
    
    ui::Button *Mode_BTN[MAX_CATE_ARE];
    cocos2d::Sprite *Mode_Box[MAX_CATE_ARE];
    ui::Text *Mode_Txt[MAX_CATE_ARE];
    ui::Text *Mode_Step[MAX_CATE_ARE];
    
    for (int i=MAX_CATE_ARE,JY=70; i>=1; i--)
    {
        if (i%2==0)
        {
            Mode_BTN[i] = ui::Button::create("Level_Frame_1.png", "Level_Frame_1.png");
        }
        else
        {
            Mode_BTN[i] = ui::Button::create("Level_Frame_2.png", "Level_Frame_2.png");
        }
        
        Mode_BTN[i]->setTouchEnabled(true);
        Mode_BTN[i]->ignoreContentAdaptWithSize(false);
        Mode_BTN[i]->setPosition(Vec2(visibleSize.width/768*(324),visibleSize.height/1024*(JY)));
        Mode_BTN[i]->setScale(scalefactorx,scalefactory);
        Main_SCView->addChild(Mode_BTN[i]);
        
        Mode_Box[i]=Sprite::create("Level_Box.png");
        Mode_Box[i]->setPosition(Mode_BTN[i]->getContentSize()/2);
        Mode_BTN[i]->addChild(Mode_Box[i]);
        
        Mode_Txt[i] = ui::Text::create(Mode_Name[i-1].c_str(),"ARLRDBD.ttf", 50);
        Mode_Txt[i]->setAnchorPoint(Vec2(0,0.5));
        Mode_Txt[i]->setPosition(Vec2(40,70));
        Mode_Txt[i]->setColor(Color3B(84, 32, 3));
        Mode_BTN[i]->addChild(Mode_Txt[i],3);
        
        Mode_Step[i] = ui::Text::create("","ARLRDBD.ttf", 50);
        Mode_Step[i]->setPosition(Vec2(490,70));
        Mode_BTN[i]->addChild(Mode_Step[i],3);
        
        Mode_BTN[i]->addClickEventListener([=](Ref* _sender) {
            SELECTED_MODE=i;
            Mode_Screen::Go_Level();
        });
        
        JY=JY+150;
    }
    
    Mode_Step[1]->setString(StringUtils::format("%d/%d",STORE_1,Total_CAT[0]));
    Mode_Step[2]->setString(StringUtils::format("%d/%d",STORE_2,Total_CAT[1]));
    Mode_Step[3]->setString(StringUtils::format("%d/%d",STORE_3,Total_CAT[2]));
    Mode_Step[4]->setString(StringUtils::format("%d/%d",STORE_4,Total_CAT[3]));
    Mode_Step[5]->setString(StringUtils::format("%d/%d",STORE_5,Total_CAT[4]));
    Mode_Step[6]->setString(StringUtils::format("%d/%d",STORE_6,Total_CAT[5]));
    Mode_Step[7]->setString(StringUtils::format("%d/%d",STORE_7,Total_CAT[6]));
    Mode_Step[8]->setString(StringUtils::format("%d/%d",STORE_8,Total_CAT[7]));
    
    Home_Btn = ui::Button::create();
    Home_Btn->setTouchEnabled(true);
    Home_Btn->ignoreContentAdaptWithSize(false);
    Home_Btn->setScale(scalefactorx,0.8*scalefactory);
    Home_Btn->loadTextures("Back_BTN.png", "Back_BTN.png");
    Home_Btn->setPosition(Vec2(visibleSize.width/768*(60), visibleSize.height/1024*(970)));
    Home_Btn->addClickEventListener([=](Ref* _sender) {
        
        Home_Btn->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scalefactorx),0.7*(scalefactory)),
                                            ScaleTo::create(0.2, 1.0*(scalefactorx),0.8*(scalefactory)),NULL));
        
        Mode_Screen::Home_Method();
    });
    this->addChild(Home_Btn,5);
    
    Lbl_lvl = Label::createWithTTF("MODES","ARLRDBD.ttf", 50);
    Lbl_lvl->setPosition(Vec2(visibleSize.width/768*(384) , visibleSize.height/1024*(970) ));
    Lbl_lvl->setScale(scalefactorx,scalefactory);
    Lbl_lvl->enableShadow();
    this->addChild(Lbl_lvl,5);
    
    
    
    //==========================================================================//
    
    auto touchListener = EventListenerTouchOneByOne::create();
    
    touchListener->onTouchBegan = CC_CALLBACK_2(Mode_Screen::onTouchBegan, this);
    touchListener->onTouchEnded = CC_CALLBACK_2(Mode_Screen::onTouchEnded, this);
    touchListener->onTouchMoved = CC_CALLBACK_2(Mode_Screen::onTouchMoved, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, this);
    
    //==========================================================================//
    
    
    return true;
}

void Mode_Screen::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
    if(keyCode == EventKeyboard::KeyCode::KEY_BACK)
    {
        auto scene1 = HelloWorld::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
    }
}

void Mode_Screen::T_P()
{
    Director::getInstance()->getEventDispatcher()->pauseEventListenersForTarget(this);
    
    scheduleOnce(schedule_selector(Mode_Screen::T_R),1.0);
}
void Mode_Screen::T_R(float dt)
{
    Director::getInstance()->getEventDispatcher()->resumeEventListenersForTarget(this);
}

void Mode_Screen::Home_Method()
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
    }
    
    auto scene1 = HelloWorld::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(1.0,scene1));
}

void Mode_Screen::Go_Level()
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_2.mp3");
    }
    
    auto scene2 = Level_Screen::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(1.0,scene2));
    
}



#pragma mark - ==== Touch Methods ======

bool Mode_Screen::onTouchBegan(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    return true;
    
}
void Mode_Screen::onTouchMoved(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
}
void Mode_Screen::onTouchEnded(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    CCLOG("x==>%f,y==>%f",locationPoint.x,locationPoint.y);
    
}

