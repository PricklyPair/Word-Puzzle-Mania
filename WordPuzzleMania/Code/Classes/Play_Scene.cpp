#include "Headers.h"

using namespace cocos2d;
using namespace CocosDenshion;

USING_NS_CC;
bool Play_Scene::reward = false;


extern "C"
{
    JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_coinReward(JNIEnv* env, jobject thiz);
};


JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_coinReward(JNIEnv* env, jobject thiz)
{
    CCLOG("**** sExported JNI method called in  C++ +++++ ");
    Play_Scene::reward = true;
    CCLOG("**** sExported JNI method called in  C++ +++++ after ");
    
}

Scene* Play_Scene::createScene()
{
    Scene *scene = Scene::create();
    Play_Scene *layer = Play_Scene::create();
    scene->addChild(layer);
    return scene;
}

bool Play_Scene::init()
{
    if ( !Layer::init() )
    {
        return false;
    }
    
    auto listener = EventListenerKeyboard::create();
      listener->onKeyReleased = CC_CALLBACK_2(Play_Scene::onKeyReleased, this);
      Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
     
    temp_RewardsAds=1000;
    ITEM_MOVE=0;
    IS_TOUCH=true;
    HINT_TMP=0;
    MOVE_COUNT=0;
    
    MAX_CHAR=4;
    TAP_TMP=0;
    
//    ValueMap Coin_Map = FileUtils::getInstance()->getValueMapFromFile("Coin_Code.plist");
    
    for (int i=0; i<MAX_CHAR; i++)
    {
        CHAR_ARRAY.push_back("");
        STORE_ARRAY.push_back("");
        MATCH_ARRAY.push_back("");
    }
    
    //==============================================================
    
    PD_1 = FileUtils::getInstance()->getValueMapFromFile("Game_Data.plist");
    
    VM_1 = PD_1.at("Level_1").asValueMap();
    VM_2 = VM_1.at("Sub_level_1").asValueMap();
    VM_3 = VM_2.at(StringUtils::format("sub_level_Sub_%d",SELECTED_LEVEL)).asValueMap();
    
    
    MAX_CATEGORY = (int)VM_2.size();
    CHAR_IS = VM_3.at("Name").asString();
    NAME_1 = VM_3.at("Main_name").asString();
    CCLOG("Name 1 is = %s ",NAME_1.c_str());
    
    Play_Scene::Divide_Show(CHAR_IS);
    Play_Scene::Divide_Name_1(NAME_1);
    
    
    std::size_t Slength = 0;
    for (char c : CHAR_IS) {
        if ((c & 0xC0) != 0x80) {
            ++Slength;
        }
    }
    
    LT_STR = {"Superb!","Well Done!","Excellent!","Wonderful!","Perfect!"};
    LT_MP3 = {"Vmp3_1.mp3","Vmp3_2.mp3","Vmp3_3.mp3","Vmp3_4.mp3","Vmp3_5.mp3"};
    MP3_ST = RAND_INT_VAL(0,4);
    
//    std::random_shuffle(std::begin(CHAR_ARRAY), std::end(CHAR_ARRAY));
    
    //====================== Ads ==================================//
    
    //============================================================//
    
    visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    scaleFactorx=visibleSize.width/768;
    scaleFactory=visibleSize.height/1024;
    
    BG=Sprite::create("PlayScene_BG.png");
    BG->setPosition(Vec2(visibleSize.width/2,visibleSize.height/2));
    BG->setScale(scaleFactorx,scaleFactory);
    this->addChild(BG);
    
    BG_frame=Sprite::create("Play_Frame.png");
    BG_frame->setPosition(Vec2(visibleSize.width/768*(384),visibleSize.height/1024*(566)));
    BG_frame->setScale(scaleFactorx,scaleFactory);
    this->addChild(BG_frame);
    
    Last_Text = ui::Text::create(LT_STR[MP3_ST].c_str(), "ARLRDBD.ttf", 80);
    Last_Text->setPosition(BG_frame->getContentSize()/2);
    Last_Text->setScale(0,0);
    BG_frame->addChild(Last_Text);
    
    for (int i=0,PX=279,PY=876; i<MAX_CHAR; i++)
    {
        Taped_Box[i]=Sprite::create("Blank_Box_2.png");
        Taped_Box[i]->setPosition(Vec2(visibleSize.width/768*(PX),visibleSize.height/1024*(PY)));
        Taped_Box[i]->setScale(scaleFactorx,scaleFactory);
        this->addChild(Taped_Box[i]);
        Taped_Box[i]->setVisible(false);
        
        Taped_Char[i]= Label::createWithTTF("","CHEESEPIZZA.ttf", 80);
        Taped_Char[i]->setPosition(Vec2(Taped_Box[i]->getContentSize().width/2,Taped_Box[i]->getContentSize().height/2+10));
        Taped_Box[i]->addChild(Taped_Char[i]);
        
        PX=PX+70;
    }
    
    for (int i=0,PX=264,PY=255; i<MAX_CHAR; i++)
    {
        Name_1_Box[i]=Sprite::create("Blank_Box.png");
        Name_1_Box[i]->setPosition(Vec2(visibleSize.width/768*(PX),visibleSize.height/1024*(PY)));
        Name_1_Box[i]->setScale(scaleFactorx,scaleFactory);
        Name_1_Box[i]->setTag(1);
        this->addChild(Name_1_Box[i]);
        
        Name_1_BBox[i]=Sprite::create("Hint_BBox.png");
        Name_1_BBox[i]->setPosition(Name_1_Box[i]->getContentSize()/2);
        Name_1_BBox[i]->setVisible(false);
        Name_1_Box[i]->addChild(Name_1_BBox[i]);
        
        Name_1_Show[i] = Label::createWithTTF("","CHEESEPIZZA.ttf", 100);
        Name_1_Show[i]->setPosition(Vec2(Name_1_Box[i]->getContentSize().width/2,Name_1_Box[i]->getContentSize().height/2+12));
        Name_1_Show[i]->setColor(Color3B(84, 32, 3));
        Name_1_Box[i]->addChild(Name_1_Show[i]);
        
        PX=PX+80;
    }
    
    for (int i=0,PX=260,PY=691; i<MAX_CHAR; i++)
    {
        Char_Box[i]=Sprite::create("Play_Box_1.png");
        Char_Box[i]->setPosition(Vec2(visibleSize.width/768*(PX),visibleSize.height/1024*(PY)));
        Char_Box[i]->setScale(scaleFactorx,scaleFactory);
        this->addChild(Char_Box[i],2);
        
        Touch_Dot[i]=Sprite::create("Play_Box_1.png");
        Touch_Dot[i]->setPosition(Vec2(visibleSize.width/768*(PX),visibleSize.height/1024*(PY)));
        Touch_Dot[i]->setScale(0.6*scaleFactorx,0.6*scaleFactory);
        Touch_Dot[i]->setTag(1);
        this->addChild(Touch_Dot[i],-1);
        
        Alphabet[i] = Label::createWithTTF(StringUtils::format("%s",CHAR_ARRAY[i].c_str()),"CHEESEPIZZA.ttf", 250);
        Alphabet[i]->setPosition(Vec2(Char_Box[i]->getContentSize().width/2,Char_Box[i]->getContentSize().height/2+22));
        Alphabet[i]->setColor(Color3B(84, 32, 3));
        Char_Box[i]->addChild(Alphabet[i]);
        
        PX=PX+250;
        
        if ((i+1)%2==0)
        {
            PY=PY-250;
            PX=260;
        }
        
    }
    
    Hint_BTN=Sprite::create("Hint_BTN.png");
    Hint_BTN->setAnchorPoint(Vec2(0.5,0));
    Hint_BTN->setPosition(Vec2(visibleSize.width/768*(609),visibleSize.height/1024*(100)));
    Hint_BTN->setScale(scaleFactorx,scaleFactory);
    Hint_BTN->setTag(1);
    this->addChild(Hint_BTN);
    
    Hint_lbl = Label::createWithTTF((StringUtils::format("%d",HINT_STORE)),"ARLRDBD.ttf", 20);
    Hint_lbl->setAnchorPoint(Vec2(0.5,0));
    Hint_lbl->setPosition(Vec2(52,50));
    Hint_lbl->setColor(Color3B(0,0,0));
    Hint_BTN->addChild(Hint_lbl);
    
    Best_lvl = Label::createWithTTF(StringUtils::format("LEVEL :- %d",SELECTED_LEVEL),"ARLRDBD.ttf", 50);
    Best_lvl->setPosition(Vec2(visibleSize.width/768*(384) , visibleSize.height/1024*(970) ));
    Best_lvl->setScale(scaleFactorx,scaleFactory);
    this->addChild(Best_lvl);
    Best_lvl->setColor(Color3B(255,255,255));
    
#pragma mark - ======== Buttons
    
    Back_BTN= ui::Button::create("Back_BTN.png","Back_BTN.png");
    Back_BTN->setTouchEnabled(true);
    Back_BTN->ignoreContentAdaptWithSize(false);
    Back_BTN->setPosition(Vec2(visibleSize.width/768*(60),visibleSize.height/1024*(970)));
    Back_BTN->setScale(scaleFactorx,0.8*scaleFactory);
    Back_BTN->addClickEventListener([=](Ref* _sender) {
        if (IS_TOUCH==true)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
            }
            
            Back_BTN->runAction(Sequence::create(ScaleTo::create(0.2, 0.9*(scaleFactorx),0.7*(scaleFactory)),
                                                 ScaleTo::create(0.2, 1.0*(scaleFactorx),0.8*(scaleFactory)),NULL));
            
        auto scene1 = Level_Screen::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
        }
    });
    this->addChild(Back_BTN);
    
    Replay_BTN= ui::Button::create("Replay_BTN.png","Replay_BTN.png");
    Replay_BTN->setAnchorPoint(Vec2(0.5,0));
    Replay_BTN->setTouchEnabled(true);
    Replay_BTN->ignoreContentAdaptWithSize(false);
    Replay_BTN->setPosition(Vec2(visibleSize.width/768*(309),visibleSize.height/1024*(100)));
    Replay_BTN->setScale(scaleFactorx,scaleFactory);
    this->addChild(Replay_BTN);
    
    Replay_BTN->addClickEventListener([=](Ref* _sender) {
        if (IS_TOUCH==true)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
            }
            
            Replay_BTN->runAction(Sequence::create(ScaleTo::create(0.2, 0.8*scaleFactorx,0.8*scaleFactory),
                                                 ScaleTo::create(0.2, 1.0*scaleFactorx,1.0*scaleFactory),NULL));
            
            auto scene1 = Play_Scene::createScene();
            Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
        }
    });
    
    
    
    
    Shop_BTN= ui::Button::create("Shop_BTN.png","Shop_BTN.png");
    Shop_BTN->setAnchorPoint(Vec2(0.5,0));
    Shop_BTN->setTouchEnabled(true);
    Shop_BTN->ignoreContentAdaptWithSize(false);
    Shop_BTN->setPosition(Vec2(visibleSize.width/768*(459),visibleSize.height/1024*(100)));
    Shop_BTN->setScale(scaleFactorx,scaleFactory);
    this->addChild(Shop_BTN);
    
    Shop_BTN->addClickEventListener([=](Ref* _sender) {
        if (IS_TOUCH==true)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
            }
            
            Shop_BTN->runAction(Sequence::create(ScaleTo::create(0.2, 0.8*scaleFactorx,0.8*scaleFactory),
                                                 ScaleTo::create(0.2, 1.0*scaleFactorx,1.0*scaleFactory),NULL));
            
            //auto scene1 = Shop_Screen::createScene();
            //Director::getInstance()->pushScene(scene1);
        }
    });
    
    Help_BTN= ui::Button::create("Help_BTN.png","Help_BTN.png");
    Help_BTN->setAnchorPoint(Vec2(0.5,0));
    Help_BTN->setTouchEnabled(true);
    Help_BTN->ignoreContentAdaptWithSize(false);
    Help_BTN->setPosition(Vec2(visibleSize.width/768*(159),visibleSize.height/1024*(100)));
    Help_BTN->setScale(scaleFactorx,scaleFactory);
    this->addChild(Help_BTN);
    
    Help_BTN->addClickEventListener([=](Ref* _sender) {
        if (IS_TOUCH==true)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
            }
            
            Help_BTN->runAction(Sequence::create(ScaleTo::create(0.2, 0.8*scaleFactorx,0.8*scaleFactory),
                                                   ScaleTo::create(0.2, 1.0*scaleFactorx,1.0*scaleFactory),NULL));
            
            Play_Scene::Tap_Pause();
            this->scheduleOnce(schedule_selector(Play_Scene::Help_Popup_Show), 0.5f);
        }
    });
    
    #if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        Shop_BTN->setPosition(Vec2(visibleSize.width/768*(459),visibleSize.height/1024*(100)));
        Replay_BTN->setPosition(Vec2(visibleSize.width/768*(309),visibleSize.height/1024*(100)));
    #elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
        Shop_BTN->setPosition(Vec2(visibleSize.width/768*(500000),visibleSize.height/1024*(500000)));
        Replay_BTN->setPosition(Vec2(visibleSize.width/768*(384),visibleSize.height/1024*(100)));
    #endif
    
#pragma mark - ======== Level Complete
    
    LC_BG=Sprite::create("LC_BG.png");
    LC_BG->setPosition(Vec2(visibleSize.width/768*(384),visibleSize.height/1024*(512)));
    LC_BG->setScale(scaleFactorx,scaleFactory);
    this->addChild(LC_BG,9);
    LC_BG->setOpacity(0);
    
    Help_Frame=Sprite::create("Help_Frame.png");
    Help_Frame->setPosition(Vec2(visibleSize.width/768*(384),visibleSize.height/1024*(550)));
    Help_Frame->setScale(0*scaleFactorx,0*scaleFactory);
    this->addChild(Help_Frame,10);
    
    Help_Close= ui::Button::create("Close_BTN.png","Close_BTN.png");
    Help_Close->setTouchEnabled(true);
    Help_Close->ignoreContentAdaptWithSize(false);
    Help_Close->setPosition(Vec2(540, 690));
    Help_Close->setTag(1);
    Help_Close->addClickEventListener([=](Ref* _sender) {
        if (Help_Close->getTag()==1)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
            }
            
            Help_Close->setTag(2);
            Help_Close->runAction(Sequence::create(ScaleTo::create(0.2, 0.8,0.8),
                                                 ScaleTo::create(0.2, 1.0,1.0),NULL));
            
            this->scheduleOnce(schedule_selector(Play_Scene::Help_Popup_Out), 0.5f);
        }
    });
    Help_Frame->addChild(Help_Close);
    
    #if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        Hint_Frame=Sprite::create("Hint_Popup_1.png");
    #elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
        Hint_Frame=Sprite::create("Hint_Popup_2.png");
    #endif
    
    Hint_Frame->setPosition(Vec2(visibleSize.width/768*(384),visibleSize.height/1024*(550)));
    Hint_Frame->setScale(0*scaleFactorx,0*scaleFactory);
    this->addChild(Hint_Frame,10);
    
    Hint_Yes= ui::Button::create("Yes_BTN.png","Yes_BTN.png");
    Hint_Yes->setTouchEnabled(true);
    Hint_Yes->setPosition(Vec2(150, 80));
    Hint_Yes->setTag(1);
    Hint_Yes->addClickEventListener([=](Ref* _sender) {
        if (Hint_Yes->getTag()==1)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
            }
            
            Hint_Yes->setTag(2);
            Hint_Yes->runAction(Sequence::create(ScaleTo::create(0.2, 0.8,0.8),
                                                   ScaleTo::create(0.2, 1.0,1.0),NULL));
            
            #if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
                auto scene1 = Shop_Screen::createScene();
                Director::getInstance()->pushScene(scene1);
            #elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
            AdCall_Jni::passint();
            AdCall_Jni::showRewardedAdmob();
            
            #endif
            
            this->scheduleOnce(schedule_selector(Play_Scene::Hint_Popup_Out), 0.5f);
        }
    });
    Hint_Frame->addChild(Hint_Yes);
    
    Hint_No= ui::Button::create("No_BTN.png","No_BTN.png");
    Hint_No->setTouchEnabled(true);
    Hint_No->setPosition(Vec2(450, 80));
    Hint_No->setTag(1);
    Hint_No->addClickEventListener([=](Ref* _sender) {
        if (Hint_No->getTag()==1)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
            }
            
            Hint_No->setTag(2);
            Hint_No->runAction(Sequence::create(ScaleTo::create(0.2, 0.8,0.8),
                                                 ScaleTo::create(0.2, 1.0,1.0),NULL));
            
            this->scheduleOnce(schedule_selector(Play_Scene::Hint_Popup_Out), 0.5f);
        }
    });
    Hint_Frame->addChild(Hint_No);
    
    #if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    Hint_No->loadTextures("No_BTN.png", "No_BTN.png");
    Hint_Yes->loadTextures("Yes_BTN.png", "Yes_BTN.png");
    Hint_Yes->setPosition(Vec2(150, 80));
    Hint_No->setPosition(Vec2(450, 80));
    #elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
    Hint_No->loadTextures("Close_BTN.png", "Close_BTN.png");
    Hint_Yes->loadTextures("Video_BTN.png", "Video_BTN.png");
    Hint_Yes->setPosition(Vec2(Hint_Frame->getContentSize().width/2, 80));
    Hint_No->setPosition(Vec2(Hint_Frame->getContentSize().width-50, Hint_Frame->getContentSize().height-45));
    #endif
    
    LC_Frame=Sprite::create("LC_Frame.png");
    LC_Frame->setPosition(Vec2(visibleSize.width/768*(384),visibleSize.height/1024*(512+1024)));
    LC_Frame->setScale(scaleFactorx,scaleFactory);
    this->addChild(LC_Frame,10);
    
    for (int i=1; i<=3; i++)
    {
        LC_BStar[i]=Sprite::create(StringUtils::format("LC_BStar_%d.png",i));
        LC_BStar[i]->setPosition(Vec2(293.5,330));
        LC_Frame->addChild(LC_BStar[i]);
        
        LC_Star[i]=Sprite::create(StringUtils::format("LC_UStar_%d.png",i));
        LC_Star[i]->setPosition(Vec2(293.5,330));
        LC_Star[i]->setOpacity(0);
        LC_Star[i]->setScale(2,2);
        LC_Frame->addChild(LC_Star[i]);
    }
    
    LC_Moves = Label::createWithTTF((StringUtils::format("%d",MOVE_COUNT)),"ARLRDBD.ttf", 40);
    LC_Moves->setPosition(Vec2(354,221));
    LC_Moves->setColor(Color3B(0,255,0));
    LC_Frame->addChild(LC_Moves);
    
    LC_Home= ui::Button::create("Menu_BTN.png","Menu_BTN.png");
    LC_Home->setTouchEnabled(true);
    LC_Home->ignoreContentAdaptWithSize(false);
    LC_Home->setPosition(Vec2(143.5, 100));
    LC_Home->addClickEventListener([=](Ref* _sender) {
        
        if (MUSIC==1)
        {
            SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
        }
        
        LC_Home->runAction(Sequence::create(ScaleTo::create(0.2, 0.8,0.8),
                                              ScaleTo::create(0.2, 1.0,1.0),NULL));
        
        auto scene1 = Level_Screen::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
    });
    LC_Frame->addChild(LC_Home);
    
    LC_Replay= ui::Button::create("Replay_BTN.png","Replay_BTN.png");
    LC_Replay->setTouchEnabled(true);
    LC_Replay->ignoreContentAdaptWithSize(false);
    LC_Replay->setPosition(Vec2(293.5, 100));
    LC_Replay->addClickEventListener([=](Ref* _sender) {
        
        if (MUSIC==1)
        {
            SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
        }
        
        LC_Replay->runAction(Sequence::create(ScaleTo::create(0.2, 0.8,0.8),
                                            ScaleTo::create(0.2, 1.0,1.0),NULL));
        
        auto scene1 = Play_Scene::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
    });
    LC_Frame->addChild(LC_Replay);
    
    LC_Next= ui::Button::create("Next_BTN.png","Next_BTN.png");
    LC_Next->setTouchEnabled(true);
    LC_Next->ignoreContentAdaptWithSize(false);
    LC_Next->setPosition(Vec2(443.5, 100));
    LC_Next->addClickEventListener([=](Ref* _sender) {
        
        if (MUSIC==1)
        {
            SimpleAudioEngine::getInstance()->playEffect("Tap_1.mp3");
        }
        
        LC_Next->runAction(Sequence::create(ScaleTo::create(0.2, 0.8,0.8),
                                              ScaleTo::create(0.2, 1.0,1.0),NULL));
        
        if (SELECTED_LEVEL<MAX_CATEGORY)
        {
            SELECTED_LEVEL++;
            
            auto scene1 = Play_Scene::createScene();
            Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
        }
        else
        {
            auto scene1 = Level_Screen::createScene();
            Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
        }
    });
    LC_Frame->addChild(LC_Next);
    
    this->scheduleUpdate();
    
    //==========================================================================//
    
    auto touchListener = EventListenerTouchOneByOne::create();
    
    touchListener->onTouchBegan = CC_CALLBACK_2(Play_Scene::onTouchBegan, this);
    touchListener->onTouchEnded = CC_CALLBACK_2(Play_Scene::onTouchEnded, this);
    touchListener->onTouchMoved = CC_CALLBACK_2(Play_Scene::onTouchMoved, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, this);
    
    //==========================================================================//
    
//    this->scheduleOnce(schedule_selector(Play_Scene::Show_Char), 0.1f);
    
    //==========================================================================//
    
    return true;
}



void Play_Scene::update(float dt)
{
    cocos2d::UserDefault::getInstance()->setIntegerForKey("HINT_STORE_KEY", HINT_STORE);
    cocos2d::UserDefault::getInstance()->flush();
    //CCLOG("I am now 123");

    if(Play_Scene::reward){
        
        HINT_STORE += 3;
      //  CCLOG("I am now ");
        cocos2d::UserDefault::getInstance()->setIntegerForKey("HINT_STORE_KEY",HINT_STORE);
        cocos2d::UserDefault::getInstance()->flush();
        Play_Scene::reward = false;
        Hint_BTN->setTag(1);
        
    }

    Hint_lbl->setString(StringUtils::format("%d",HINT_STORE));
    
}

void Play_Scene::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
    if(keyCode == EventKeyboard::KeyCode::KEY_BACK)
    {
        auto scene1 = Level_Screen::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
    }
}


#pragma mark - ======== Method

void Play_Scene::Divide_Show(std::string STR)
{
    for(size_t i = 0,k = 0; i < STR.length();)
    {
        int cplen = 1;
        if((STR[i] & 0xf8) == 0xf0) cplen = 4;
        else if((STR[i] & 0xf0) == 0xe0) cplen = 3;
        else if((STR[i] & 0xe0) == 0xc0) cplen = 2;
        if((i + cplen) > STR.length()) cplen = 1;
        CHAR_ARRAY[k++] = STR.substr(i, cplen);
        i += cplen;
    }
}

void Play_Scene::Divide_Name_1(std::string STR)
{
    for(size_t i = 0,k = 0; i < STR.length();)
    {
        int cplen = 1;
        if((STR[i] & 0xf8) == 0xf0) cplen = 4;
        else if((STR[i] & 0xf0) == 0xe0) cplen = 3;
        else if((STR[i] & 0xe0) == 0xc0) cplen = 2;
        if((i + cplen) > STR.length()) cplen = 1;
        MATCH_ARRAY[k++] = STR.substr(i, cplen);
        i += cplen;
    }
}

void Play_Scene::Name_1_Check(int N)
{
    for (int i=0; i<MAX_CHAR; i++)
    {
        if ( (STORE_ARRAY[i]==MATCH_ARRAY[i]) && (TAP_TMP==3))
        {
            N++;
            
            if (N==MAX_CHAR)
            {
                Director::getInstance()->getEventDispatcher()->pauseEventListenersForTarget(this);
                IS_TOUCH=false;
                
                CCLOG("Match 1");
                
                if (MUSIC==1)
                {
                    SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_3.mp3");
                }
                
                Clean_Part=ParticleSystemQuad::create("Clear_Part.plist");
                Clean_Part->setPosition(Vec2(visibleSize.width/768*(384), visibleSize.height/1024*(512)));
                Clean_Part->setScaleX(scaleFactorx);
                Clean_Part->setScaleY(scaleFactory);
                this->addChild(Clean_Part,100);
                
                    for (int i=0; i<MAX_CHAR; i++)
                    {
                        Name_1_Show[i]->setString(StringUtils::format("%s",MATCH_ARRAY[i].c_str()));
                        Name_1_Show[i]->setOpacity(255);
                        Name_1_BBox[i]->setVisible(true);
                        Name_1_Show[i]->runAction(Sequence::create(ScaleTo::create(0.2, 1.5,1.5),ScaleTo::create(0.2, 1.0,1.0), NULL));
                        Touch_Dot[i]->setTag(100);
                    }
                
                this->scheduleOnce(schedule_selector(Play_Scene::Char_Out), 1.0f);
            }
        }
    }
}


void Play_Scene::Char_Out(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Crush_S.mp3");
    }
    
    for (int i=0; i<MAX_CHAR; i++)
    {
        auto J1 = JumpTo::create(1.0, Vec2(visibleSize.width/768*(RAND_FLOAT_VAL(0,768)),Char_Box[i]->getPositionY()-visibleSize.height/1024*(1024)), 500, 1);
        auto R1 = RotateBy::create(1.0, 360);
        auto SPW = Spawn::create(J1,R1, NULL);
        Char_Box[i]->runAction(SPW);
    }
    
    auto DT = DelayTime::create(1.0);
    auto S1 = ScaleTo::create(0.5, 1,1);
    Last_Text->runAction(Sequence::create(DT,S1, NULL));
    
    this->scheduleOnce(schedule_selector(Play_Scene::Voc_Mp3), 1.0f);
    this->scheduleOnce(schedule_selector(Play_Scene::LEVEL_COMPLETE), 2.0f);
}

void Play_Scene::Voc_Mp3(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect(LT_MP3[MP3_ST].c_str());
    }
}

void Play_Scene::Tap_Pause()
{
    Director::getInstance()->getEventDispatcher()->pauseEventListenersForTarget(this);
    IS_TOUCH=false;
}

void Play_Scene::Tap_Resume(float dt)
{
    Director::getInstance()->getEventDispatcher()->resumeEventListenersForTarget(this);
    IS_TOUCH=true;
}

void Play_Scene::Show_Hint()
{
    if (HINT_TMP<MAX_CHAR)
    {
        HINT_STORE--;
        Hint_lbl->setString(StringUtils::format("%d",HINT_STORE));
        
        cocos2d::UserDefault::getInstance()->setIntegerForKey("HINT_STORE_KEY", HINT_STORE);
        cocos2d::UserDefault::getInstance()->flush();
        
        Name_1_Show[HINT_TMP]->setString(StringUtils::format("%s",MATCH_ARRAY[HINT_TMP].c_str()));
        Name_1_Show[HINT_TMP]->setOpacity(255);
        Name_1_BBox[HINT_TMP]->setVisible(true);
        
        HINT_TMP++;
    }
    
}

void Play_Scene::Help_Popup_Show(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_7.mp3");
    }
    
    Help_Close->setTag(1);
    
    LC_BG->runAction(FadeIn::create(1.0));
    Help_Frame->runAction(EaseBounceInOut::create(ScaleTo::create(1.0, 1.0*scaleFactorx,1.0*scaleFactory)));
}
void Play_Scene::Help_Popup_Out(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_4.mp3");
    }
    
    Help_Close->setTag(2);
    
    LC_BG->runAction(FadeOut::create(1.0));
    Help_Frame->runAction(EaseBounceInOut::create(ScaleTo::create(1.0, 0*scaleFactorx,0*scaleFactory)));
    
    this->scheduleOnce(schedule_selector(Play_Scene::Tap_Resume), 1.0f);
}

void Play_Scene::Hint_Popup_Show(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_7.mp3");
    }
    
    Hint_Yes->setTag(1);
    Hint_No->setTag(1);
    
    LC_BG->runAction(FadeIn::create(1.0));
    Hint_Frame->runAction(EaseBounceInOut::create(ScaleTo::create(1.0, 1.0*scaleFactorx,1.0*scaleFactory)));
}
void Play_Scene::Hint_Popup_Out(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_4.mp3");
    }
    
    Hint_Yes->setTag(2);
    Hint_No->setTag(2);
    
    LC_BG->runAction(FadeOut::create(1.0));
    Hint_Frame->runAction(EaseBounceInOut::create(ScaleTo::create(1.0, 0*scaleFactorx,0*scaleFactory)));
    
    this->scheduleOnce(schedule_selector(Play_Scene::Tap_Resume), 1.0f);
}

void Play_Scene::LEVEL_COMPLETE(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Claps.mp3");
    }
    
    for (int i=0; i<MAX_CHAR; i++)
    {
        this->reorderChild(Name_1_Box[i], 8);
    }
    
    LC_Moves->setString((StringUtils::format("%d",MOVE_COUNT)));
    
    LC_BG->runAction(FadeIn::create(1.0));
    LC_Frame->runAction(EaseBackInOut::create(MoveTo::create(1.0, Vec2(visibleSize.width/768*384, visibleSize.height/1024*512))));
    
    if ( (SELECTED_LEVEL==STORE_1) && (STORE_1<MAX_CATEGORY) )
    {
        STORE_1++;
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_1_KEY", STORE_1);
        cocos2d::UserDefault::getInstance()->flush();
    }
    else if ( STORE_1==MAX_CATEGORY )
    {
        STAR_L1=1;
        cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L1_KEY", STAR_L1);
        cocos2d::UserDefault::getInstance()->flush();
    }
    
    this->scheduleOnce(schedule_selector(Play_Scene::STAR_Show), 1.0f);
}

void Play_Scene::STAR_Show(float dt)
{
    Comp_Part=ParticleSystemQuad::create("LC_Part.plist");
    Comp_Part->setPosition(Vec2(visibleSize.width/768*384, visibleSize.height/1024*512));
    Comp_Part->setScaleX(scaleFactorx);
    Comp_Part->setScaleY(scaleFactory);
    this->addChild(Comp_Part,9);
    
    if (MOVE_COUNT>0 && MOVE_COUNT<5)
    {
        CCLOG("3 Star");
        
        Play_Scene::STAR_Act(LC_Star[1],0,3);
        Play_Scene::STAR_Act(LC_Star[2],0.5,3);
        Play_Scene::STAR_Act(LC_Star[3],1.0,3);
        
        this->schedule(SEL_SCHEDULE(&Play_Scene::LC_MP3), 0.5, 2, 0);
        this->scheduleOnce(schedule_selector(Play_Scene::Stop_Star_Mp3), 1.5f);
    }
    else if (MOVE_COUNT>=5 && MOVE_COUNT<10)
    {
        CCLOG("2 Star");
        Play_Scene::STAR_Act(LC_Star[1],0,2);
        Play_Scene::STAR_Act(LC_Star[2],0.5,2);
        
        this->schedule(SEL_SCHEDULE(&Play_Scene::LC_MP3), 0.5, 1, 0);
        this->scheduleOnce(schedule_selector(Play_Scene::Stop_Star_Mp3), 1.0f);
    }
    else if (MOVE_COUNT>=10)
    {
        CCLOG("1 Star");
        Play_Scene::STAR_Act(LC_Star[1],0,1);
        
        this->schedule(SEL_SCHEDULE(&Play_Scene::LC_MP3), 0.5, 0, 0);
        this->scheduleOnce(schedule_selector(Play_Scene::Stop_Star_Mp3), 0.5f);
    }
}

void Play_Scene::LC_MP3()
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Tap_10.mp3");
    }
}

void Play_Scene::Stop_Star_Mp3(float dt)
{
    LOAD_ADD++;
    if (LOAD_ADD==2)
    {
       AdCall_Jni::showFullScreenAd();
        LOAD_ADD=0;
    }
}

void Play_Scene::STAR_Act(Sprite *S,float F,int N)
{
    auto F1 = DelayTime::create(F);
    auto O1 = FadeIn::create(0);
    auto S1 = EaseBounceOut::create(ScaleTo::create(0.5, 1,1));
    S->runAction(Sequence::create(F1,O1,S1, NULL));
    
    LC_Frame->setPosition(Vec2(visibleSize.width/768*384, visibleSize.height/1024*512));
    LC_Frame->stopAllActions();
    
    auto DT = DelayTime::create(0.3);
    auto SS1 = ScaleTo::create(0.1, 0.95*scaleFactorx,0.95*scaleFactory);
    auto SS2 = ScaleTo::create(0.1, 1*scaleFactorx,1*scaleFactory);
    auto SEQ = Sequence::create(DT,SS1,SS2, NULL);
    LC_Frame->runAction(Repeat::create(SEQ, N));
}

#pragma mark - ======== Touch Begin


bool Play_Scene::onTouchBegan(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    
    
    if (IS_TOUCH==true)
    {
        CCLOG("click hint");
        if (Hint_BTN->getBoundingBox().containsPoint(locationPoint) && Hint_BTN->getTag()==1)
        {
            CCLOG("click hint 123");
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_6.mp3");
            }
            
            if (HINT_TMP==(MAX_CHAR-1))
            {
                Hint_BTN->setTag(2);
            }
            
            Hint_BTN->runAction(Sequence::create(ScaleTo::create(0.2, 0.8*scaleFactorx,0.8*scaleFactory),
                                                 ScaleTo::create(0.2, 1.0*scaleFactorx,1.0*scaleFactory),NULL));
            
            if (HINT_STORE<=0)
            {
                Play_Scene::Tap_Pause();
                this->scheduleOnce(schedule_selector(Play_Scene::Hint_Popup_Show), 0.5f);
            }
            else
            {
                Play_Scene::Show_Hint();
            }
            
        }
        
        for (int i=0; i<MAX_CHAR; i++)
        {
            if ((Touch_Dot[i]->getBoundingBox().containsPoint(locationPoint)) && (Touch_Dot[i]->getTag()==1) )
            {
                if (MUSIC==1)
                {
                    SimpleAudioEngine::getInstance()->playEffect("Tap_2.mp3");
                }
                
                Touch_Dot[i]->setTag(2);
                Char_Box[i]->setOpacity(150);
                CCLOG("[%d] Tag is 2",i);
                CCLOG("*************************");
                
                MOVE_COUNT++;
                Taped_Box[TAP_TMP]->setVisible(true);
                Taped_Char[TAP_TMP]->setString(StringUtils::format("%s",CHAR_ARRAY[i].c_str()));
                
                STORE_ARRAY[TAP_TMP]=CHAR_ARRAY[i].c_str();
                ITEM_MOVE=1;
            }
        }
        
    }
    
    return true;
}

#pragma mark - ======== Touch Move

void Play_Scene::onTouchMoved(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    if (ITEM_MOVE==1)
    {
        for (int i=0,j=0; i<MAX_CHAR; i++)
        {
            if ((Touch_Dot[i]->getBoundingBox().containsPoint(locationPoint)) && (Touch_Dot[i]->getTag()==1) )
            {
                while (j<MAX_CHAR)
                {
                    if (Touch_Dot[j]->getTag()==2)
                    {
                        Touch_Dot[j]->setTag(3);
                        CCLOG("[%d] Tag is 3",j);
                    }
                    else if (Touch_Dot[j]->getTag()==3)
                    {
                        Touch_Dot[j]->setTag(4);
                        CCLOG("[%d] Tag is 4",j);
                    }
                    else if (Touch_Dot[j]->getTag()==4)
                    {
                        Touch_Dot[j]->setTag(5);
                        CCLOG("[%d] Tag is 5",j);
                    }
                    
                    j++;
                }
                
                Touch_Dot[i]->setTag(2);
                Char_Box[i]->setOpacity(150);
                CCLOG("[%d] Tag is 2",i);
                CCLOG("*************************");
                
                if (TAP_TMP<MAX_CHAR)
                {
                    if (MUSIC==1)
                    {
                        SimpleAudioEngine::getInstance()->playEffect("Tap_2.mp3");
                    }
                    
                    TAP_TMP++;
                    Taped_Box[TAP_TMP]->setVisible(true);
                    Taped_Char[TAP_TMP]->setString(StringUtils::format("%s",CHAR_ARRAY[i].c_str()));
                    
                    STORE_ARRAY[TAP_TMP]=CHAR_ARRAY[i].c_str();
                }
            }
            else if ( (Touch_Dot[i]->getBoundingBox().containsPoint(locationPoint)) && (Touch_Dot[i]->getTag()==3) )
            {
                while (j<MAX_CHAR)
                {
                    if (Touch_Dot[j]->getTag()==2)
                    {
                        Touch_Dot[j]->setTag(1);
                        Char_Box[j]->setOpacity(255);
                        CCLOG("[%d] Tag is 1",j);
                    }
                    else if (Touch_Dot[j]->getTag()==4)
                    {
                        Touch_Dot[j]->setTag(3);
                        Char_Box[j]->setOpacity(150);
                        CCLOG("[%d] Tag is 3",j);
                    }
                    else if (Touch_Dot[j]->getTag()==5)
                    {
                        Touch_Dot[j]->setTag(4);
                        Char_Box[j]->setOpacity(150);
                        CCLOG("[%d] Tag is 4",j);
                    }
                    
                    j++;
                }
                
                if (MUSIC==1)
                {
                    SimpleAudioEngine::getInstance()->playEffect("Tap_2.mp3");
                }
                
                Touch_Dot[i]->setTag(2);
                Char_Box[i]->setOpacity(150);
                CCLOG("[%d] Tag is 2",i);
                CCLOG("*************************");
                
                TAP_TMP--;
                Taped_Box[TAP_TMP+1]->setVisible(false);
                Taped_Char[TAP_TMP+1]->setString(StringUtils::format("%s",CHAR_ARRAY[i].c_str()));
            }
        }
    }
}

#pragma mark - ======== Touch Ended

void Play_Scene::onTouchEnded(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    //    CCLOG("X==>%f,Y==%f",locationPoint.x,locationPoint.y);
    
    ITEM_MOVE=0;
    
    for (int i=0; i<MAX_CHAR; i++)
    {
        Play_Scene::Name_1_Check(0);
        Touch_Dot[i]->setTag(1);
        Char_Box[i]->setOpacity(255);
        
        TAP_TMP=0;
        Taped_Box[i]->setVisible(false);
        Taped_Char[i]->setString("");
    }
}

