#include "Headers.h"

using namespace cocos2d;
using namespace CocosDenshion;

USING_NS_CC;

Scene* Level_Screen::createScene()
{
    Scene *scene = Scene::create();
    Level_Screen *layer = Level_Screen::create();
    scene->addChild(layer);
    return scene;
}

bool Level_Screen::init()
{
    if ( !Layer::init() )
    {
        return false;
    }
    
    SOUND_ARE=0;
    
    auto listener = EventListenerKeyboard::create();
    listener->onKeyReleased = CC_CALLBACK_2(Level_Screen::onKeyReleased, this);
    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
    
    //============================================================//
   
    visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    scalefactorx=visibleSize.width/768;
    scalefactory=visibleSize.height/1024;
    
    Data_P1 = FileUtils::getInstance()->getValueMapFromFile("Game_Data.plist");
    Data_P2 = Data_P1.at("Level_1").asValueMap();
    Data_P3 = Data_P2.at(StringUtils::format("Sub_level_%d",SELECTED_MODE)).asValueMap();
    MAX_CATE_ARE = (int)Data_P3.size();
    
    Mode_A1 = Data_P1.at("Modes").asValueVector();
    Lvl_Name = Mode_A1.at(SELECTED_MODE-1).asString();
    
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
    ui::Text *Mode_Txt[MAX_CATE_ARE];
    cocos2d::Sprite *Solved[MAX_CATE_ARE];
    cocos2d::Sprite *Mode_Lock[MAX_CATE_ARE];
    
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
        
        Mode_BTN[i]->setTouchEnabled(false);
        Mode_BTN[i]->ignoreContentAdaptWithSize(false);
        Mode_BTN[i]->setPosition(Vec2(visibleSize.width/768*(324),visibleSize.height/1024*(JY)));
        Mode_BTN[i]->setScale(scalefactorx,scalefactory);
        Mode_BTN[i]->setOpacity(150);
        Main_SCView->addChild(Mode_BTN[i]);
        
        Mode_Txt[i] = ui::Text::create(StringUtils::format("LEVEL :- %d",i),"ARLRDBD.ttf", 60);
        Mode_Txt[i]->setAnchorPoint(Vec2(0,0.5));
        Mode_Txt[i]->setPosition(Vec2(50,70));
        Mode_Txt[i]->setColor(Color3B(84, 32, 3));
        Mode_Txt[i]->setOpacity(150);
        Mode_BTN[i]->addChild(Mode_Txt[i]);
        
        Solved[i]=Sprite::create("Level_Star.png");
        Solved[i]->setPosition(Vec2(500,70));
        Solved[i]->setVisible(false);
        Mode_BTN[i]->addChild(Solved[i]);
        
        Mode_Lock[i]=Sprite::create("Lock.png");
        Mode_Lock[i]->setPosition(Vec2(500,70));
        Mode_Lock[i]->setVisible(true);
        Mode_BTN[i]->addChild(Mode_Lock[i]);
        
        Mode_BTN[i]->addClickEventListener([=](Ref* _sender) {
            
                SELECTED_LEVEL=i;
                Level_Screen::Go_Level();
        });
        
        JY=JY+150;
        
    }
    
    Home_Btn = ui::Button::create();
    Home_Btn->setTouchEnabled(true);
    Home_Btn->ignoreContentAdaptWithSize(false);
    Home_Btn->setScale(scalefactorx,0.8*scalefactory);
    Home_Btn->loadTextures("Back_BTN.png", "Back_BTN.png");
    Home_Btn->setPosition(Vec2(visibleSize.width/768*(60), visibleSize.height/1024*(970)));
    Home_Btn->addClickEventListener([=](Ref* _sender) {
        
        Home_Btn->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scalefactorx),0.7*(scalefactory)),
                                             ScaleTo::create(0.2, 1.0*(scalefactorx),0.8*(scalefactory)),NULL));
        
        Level_Screen::Home_Method();
    });
    this->addChild(Home_Btn,5);
    
    Lbl_lvl = Label::createWithTTF(StringUtils::format("%s",Lvl_Name.c_str()),"ARLRDBD.ttf", 50);
    Lbl_lvl->setPosition(Vec2(visibleSize.width/768*(384) , visibleSize.height/1024*(970) ));
    Lbl_lvl->setScale(scalefactorx,scalefactory);
    Lbl_lvl->enableShadow();
    this->addChild(Lbl_lvl,5);
    
    
    if (SELECTED_MODE==1)
    {
        for (int i=1;i<=(STORE_1);i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_1)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_1) && (STAR_L1==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    else if (SELECTED_MODE==2)
    {
        for (int i=1;i<=STORE_2;i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_2)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_2) && (STAR_L2==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    else if (SELECTED_MODE==3)
    {
        for (int i=1;i<=STORE_3;i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_3)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_3) && (STAR_L3==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    else if (SELECTED_MODE==4)
    {
        for (int i=1;i<=STORE_4;i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_4)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_4) && (STAR_L4==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    else if (SELECTED_MODE==5)
    {
        for (int i=1;i<=STORE_5;i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_5)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_5) && (STAR_L5==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    else if (SELECTED_MODE==6)
    {
        for (int i=1;i<=STORE_6;i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_6)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_6) && (STAR_L6==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    else if (SELECTED_MODE==7)
    {
        for (int i=1;i<=STORE_7;i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_7)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_7) && (STAR_L7==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    else if (SELECTED_MODE==8)
    {
        for (int i=1;i<=STORE_8;i++)
        {
            Mode_BTN[i]->setOpacity(255);
            Mode_Txt[i]->setOpacity(255);
            Mode_BTN[i]->setTouchEnabled(true);
            Mode_Lock[i]->setVisible(false);
            
            if (i<STORE_8)
            {
                Solved[i]->setVisible(true);
            }
            else if ( (i==STORE_8) && (STAR_L8==1) )
            {
                Solved[i]->setVisible(true);
            }
        }
    }
    
    
    //==========================================================================//
    
    auto touchListener = EventListenerTouchOneByOne::create();
    
    touchListener->onTouchBegan = CC_CALLBACK_2(Level_Screen::onTouchBegan, this);
    touchListener->onTouchEnded = CC_CALLBACK_2(Level_Screen::onTouchEnded, this);
    touchListener->onTouchMoved = CC_CALLBACK_2(Level_Screen::onTouchMoved, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, this);
    
    //==========================================================================//
    
    
    return true;
}

void Level_Screen::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
    if(keyCode == EventKeyboard::KeyCode::KEY_BACK)
    {
        auto scene1 = Mode_Screen::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
    }
}

void Level_Screen::T_P()
{
    Director::getInstance()->getEventDispatcher()->pauseEventListenersForTarget(this);
    
    scheduleOnce(schedule_selector(Level_Screen::T_R),1.0);
}
void Level_Screen::T_R(float dt)
{
    Director::getInstance()->getEventDispatcher()->resumeEventListenersForTarget(this);
}

void Level_Screen::Home_Method()
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
    }
    
    auto scene1 = Mode_Screen::createScene();
    Director::getInstance()->replaceScene(TransitionFade::create(1.0,scene1));
}

void Level_Screen::Go_Level()
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_3.mp3");
    }
    
    if (SELECTED_MODE==1)
    {
        auto scene2 = Play_Scene::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(1.0,scene2));
    }
    else
    {
        auto scene2 = Play_Scene_2::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(1.0,scene2));
    }
}



#pragma mark - ==== Touch Methods ======

bool Level_Screen::onTouchBegan(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    return true;
    
}
void Level_Screen::onTouchMoved(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
}
void Level_Screen::onTouchEnded(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    CCLOG("x==>%f,y==>%f",locationPoint.x,locationPoint.y);
    
}

