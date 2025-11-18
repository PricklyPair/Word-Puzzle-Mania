#include "Headers.h"

using namespace cocos2d;
using namespace CocosDenshion;

USING_NS_CC;
bool Play_Scene_2::reward = false;


extern "C"
{
    JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_coinRewardSecond(JNIEnv* env, jobject thiz);
};


JNIEXPORT void JNICALL Java_org_cocos2dx_cpp_AppActivity_coinRewardSecond(JNIEnv* env, jobject thiz)
{
    CCLOG("**** sExported JNI method called in  C++ +++++ ");
    Play_Scene_2::reward = true;
    CCLOG("**** sExported JNI method called in  C++ +++++ after ");
    
}
Scene* Play_Scene_2::createScene()
{
    Scene *scene = Scene::create();
    Play_Scene_2 *layer = Play_Scene_2::create();
    scene->addChild(layer);
    return scene;
}

bool Play_Scene_2::init()
{
    if ( !Layer::init() )
    {
        return false;
    }
    
    auto listener = EventListenerKeyboard::create();
    listener->onKeyReleased = CC_CALLBACK_2(Play_Scene_2::onKeyReleased, this);
    Director::getInstance()->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
    temp_RewardsAds=2000;
    ITEM_MOVE=0;
    IS_TOUCH=true;
    HINT_TMP_1=0;
    HINT_TMP_2=0;
    MOVE_COUNT=0;
    
    NAME_X=70;
    MAX_CHAR=9;
    CHECK_TMP=true;
    COMP_NAME_1=false;
    COMP_NAME_2=false;
    PSBLT_BOOL=true;
    HINT_LOOP=true;
    
    TAP_TMP=0;
    
//    ValueMap Coin_Map = FileUtils::getInstance()->getValueMapFromFile("Coin_Code.plist");
    
    for (int i=0; i<MAX_CHAR; i++)
    {
        Touch_Bool[i]=1;
        CHAR_ARRAY.push_back("");
        STORE_ARRAY.push_back("");
        MATCH_ARRAY_1.push_back("");
        MATCH_ARRAY_2.push_back("");
        
        Change_Posi[i]=true;
    }
    
    //==============================================================
    
    PD_1 = FileUtils::getInstance()->getValueMapFromFile("Game_Data.plist");
    VM_1 = PD_1.at("Level_1").asValueMap();
    VM_2 = VM_1.at(StringUtils::format("Sub_level_%d",SELECTED_MODE)).asValueMap();
    VM_3 = VM_2.at(StringUtils::format("sub_level_Sub_%d",SELECTED_LEVEL)).asValueMap();
    
    MAX_CATEGORY = (int)VM_2.size();
    CHAR_IS = VM_3.at("Name").asString();
    NAME_1 = VM_3.at("Main_name_1").asString();
    NAME_2 = VM_3.at("Main_name_2").asString();
    NAME_1_LNTH = (int)NAME_1.size();
    NAME_2_LNTH = (int)NAME_2.size();
    CCLOG("Max Category are = %d ",MAX_CATEGORY);
    CCLOG("Name 1 is = %s ",NAME_1.c_str());
    CCLOG("Name 1 Size = %d ",NAME_1_LNTH);
    CCLOG("Name 2 is = %s ",NAME_2.c_str());
    CCLOG("Name 2 Size = %d ",NAME_2_LNTH);
    
    Play_Scene_2::Divide_Show(CHAR_IS);
    Play_Scene_2::Divide_Name_1(NAME_1);
    Play_Scene_2::Divide_Name_2(NAME_2);
    
    std::size_t Slength = 0;
    for (char c : CHAR_IS) {
        if ((c & 0xC0) != 0x80) {
            ++Slength;
        }
    }
    
    LT_STR = {"Superb!","Well Done!","Excellent!","Wonderful!","Perfect!"};
    LT_MP3 = {"Vmp3_1.mp3","Vmp3_2.mp3","Vmp3_3.mp3","Vmp3_4.mp3","Vmp3_5.mp3"};
    MP3_ST = RAND_INT_VAL(0,4);
    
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
    
    for (int i=0,PX=NAME_X,PY=878; i<MAX_CHAR; i++)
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
    
    for (int i=0,PX=NAME_X,PY=255; i<MAX_CHAR; i++)
    {
        Name_1_Box[i]=Sprite::create("Blank_Box_2.png");
        Name_1_Box[i]->setPosition(Vec2(visibleSize.width/768*(PX),visibleSize.height/1024*(PY)));
        Name_1_Box[i]->setScale(scaleFactorx,scaleFactory);
        Name_1_Box[i]->setTag(1);
        this->addChild(Name_1_Box[i]);
        
        Name_1_BBox[i]=Sprite::create("Hint_BBox_2.png");
        Name_1_BBox[i]->setPosition(Name_1_Box[i]->getContentSize()/2);
        Name_1_BBox[i]->setVisible(false);
        Name_1_Box[i]->addChild(Name_1_BBox[i]);
        
        Name_1_Show[i] = Label::createWithTTF("","CHEESEPIZZA.ttf", 80);
        Name_1_Show[i]->setPosition(Vec2(Name_1_Box[i]->getContentSize().width/2,Name_1_Box[i]->getContentSize().height/2+12));
        Name_1_Show[i]->setColor(Color3B(84, 32, 3));
        Name_1_Box[i]->addChild(Name_1_Show[i]);
        
        if (i==(NAME_1_LNTH-1))
        {
            PX=PX+110;
        }
        else
        {
            PX=PX+75;
        }
    }
    
    for (int i=0,PX=219,PY=734; i<MAX_CHAR; i++)
    {
        Char_Box[i]=Sprite::create("Play_Box_2.png");
        Char_Box[i]->setPosition(Vec2(visibleSize.width/768*(PX),visibleSize.height/1024*(PY)));
        Char_Box[i]->setScale(scaleFactorx,scaleFactory);
        this->addChild(Char_Box[i],2);
        
        Touch_Dot[i]=Sprite::create("Play_Box_1.png");
        Touch_Dot[i]->setPosition(Vec2(visibleSize.width/768*(PX),visibleSize.height/1024*(PY)));
        Touch_Dot[i]->setScale(0.6*scaleFactorx,0.6*scaleFactory);
        Touch_Dot[i]->setTag(1);
        this->addChild(Touch_Dot[i],-1);
        
        Alphabet[i] = Label::createWithTTF(StringUtils::format("%s",CHAR_ARRAY[i].c_str()),"CHEESEPIZZA.ttf", 200);
        Alphabet[i]->setPosition(Vec2(Char_Box[i]->getContentSize().width/2,Char_Box[i]->getContentSize().height/2+22));
        Alphabet[i]->setColor(Color3B(84, 32, 3));
        Char_Box[i]->addChild(Alphabet[i]);
        
        PX=PX+167;
        
        if ((i+1)%3==0)
        {
            PY=PY-168;
            PX=219;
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
    this->addChild(Best_lvl,3);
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
            
            auto scene1 = Play_Scene_2::createScene();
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
            
            Play_Scene_2::Tap_Pause();
            this->scheduleOnce(schedule_selector(Play_Scene_2::Help_Popup_Show), 0.5f);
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
            
            this->scheduleOnce(schedule_selector(Play_Scene_2::Help_Popup_Out), 0.5f);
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
                AdCall_Jni::passintsecond();
                AdCall_Jni::showRewardedAdmob();
            
            #endif
            
            
            this->scheduleOnce(schedule_selector(Play_Scene_2::Hint_Popup_Out), 0.5f);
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
            
            this->scheduleOnce(schedule_selector(Play_Scene_2::Hint_Popup_Out), 0.5f);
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
        
        auto scene1 = Play_Scene_2::createScene();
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
            
            auto scene1 = Play_Scene_2::createScene();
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
    
    touchListener->onTouchBegan = CC_CALLBACK_2(Play_Scene_2::onTouchBegan, this);
    touchListener->onTouchEnded = CC_CALLBACK_2(Play_Scene_2::onTouchEnded, this);
    touchListener->onTouchMoved = CC_CALLBACK_2(Play_Scene_2::onTouchMoved, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(touchListener, this);
    
    //==========================================================================//
    
    //    this->scheduleOnce(schedule_selector(Play_Scene_2::Show_Char), 0.1f);
    
    //==========================================================================//
    
    return true;
}

void Play_Scene_2::update(float dt)
{
    cocos2d::UserDefault::getInstance()->setIntegerForKey("HINT_STORE_KEY", HINT_STORE);
    cocos2d::UserDefault::getInstance()->flush();
    //CCLOG("I am now 123");

    if(Play_Scene_2::reward){
        
        HINT_STORE += 3;
      //  CCLOG("I am now ");
        cocos2d::UserDefault::getInstance()->setIntegerForKey("HINT_STORE_KEY",HINT_STORE);
        cocos2d::UserDefault::getInstance()->flush();
        Play_Scene_2::reward = false;
        Hint_BTN->setTag(1);
        
    }

    Hint_lbl->setString(StringUtils::format("%d",HINT_STORE));
    
}

void Play_Scene_2::onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event)
{
    if(keyCode == EventKeyboard::KeyCode::KEY_BACK)
    {
        auto scene1 = Level_Screen::createScene();
        Director::getInstance()->replaceScene(TransitionFade::create(0.5,scene1));
    }
}

#pragma mark - ======== Method

void Play_Scene_2::Divide_Show(std::string STR)
{
    for(size_t i = 0,k = 0; i < STR.length();)
    {
        int cplen = 1;
        if((STR[i] & 0xf8) == 0xf0) cplen = 4;
        else if((STR[i] & 0xf0) == 0xe0) cplen = 3;
        else if((STR[i] & 0xe0) == 0xc0) cplen = 2;
        if((i + cplen) > STR.length()) cplen = 1;
        //        CCLOG("Char is = %s ",STR.substr(i, cplen).c_str());
        CHAR_ARRAY[k++] = STR.substr(i, cplen);
        // std::cout << text.substr(i, cplen) << "\n";
        i += cplen;
    }
}

void Play_Scene_2::Divide_Name_1(std::string STR)
{
    for(size_t i = 0,k = 0; i < STR.length();)
    {
        int cplen = 1;
        if((STR[i] & 0xf8) == 0xf0) cplen = 4;
        else if((STR[i] & 0xf0) == 0xe0) cplen = 3;
        else if((STR[i] & 0xe0) == 0xc0) cplen = 2;
        if((i + cplen) > STR.length()) cplen = 1;
        //        CCLOG("Name 1 is = %s ",STR.substr(i, cplen).c_str());
        MATCH_ARRAY_1[k++] = STR.substr(i, cplen);
        // std::cout << text.substr(i, cplen) << "\n";
        i += cplen;
    }
}

void Play_Scene_2::Divide_Name_2(std::string STR)
{
    for(size_t i = 0,k = 0; i < STR.length();)
    {
        int cplen = 1;
        if((STR[i] & 0xf8) == 0xf0) cplen = 4;
        else if((STR[i] & 0xf0) == 0xe0) cplen = 3;
        else if((STR[i] & 0xe0) == 0xc0) cplen = 2;
        if((i + cplen) > STR.length()) cplen = 1;
        //        CCLOG("Name 1 is = %s ",STR.substr(i, cplen).c_str());
        MATCH_ARRAY_2[k++] = STR.substr(i, cplen);
        // std::cout << text.substr(i, cplen) << "\n";
        i += cplen;
    }
}

void Play_Scene_2::Name_1_Check(int N)
{
    for (int i=0; i<NAME_1_LNTH; i++)
    {
        if ( (STORE_ARRAY[i]==MATCH_ARRAY_1[i]) && (TAP_TMP==(NAME_1_LNTH-1)) )
        {
            N++;
            
            if (N==NAME_1_LNTH)
            {
                Play_Scene_2::TOUCH_PAUSE();
                
                CCLOG("Match 1");
                CHECK_TMP=false;
                
                if (MUSIC==1)
                {
                    SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_3.mp3");
                }
                
                Clean_Part=ParticleSystemQuad::create("Clear_Part.plist");
                Clean_Part->setPosition(Vec2(visibleSize.width/768*(384), visibleSize.height/1024*(512)));
                Clean_Part->setScaleX(scaleFactorx);
                Clean_Part->setScaleY(scaleFactory);
                this->addChild(Clean_Part,100);
                
                for (int i=0; i<NAME_1_LNTH; i++)
                {
                    Name_1_Show[i]->setString(StringUtils::format("%s",MATCH_ARRAY_1[i].c_str()));
                    Name_1_Show[i]->setOpacity(255);
                    Name_1_BBox[i]->setVisible(true);
                    Name_1_Show[i]->runAction(Sequence::create(ScaleTo::create(0.2, 1.5,1.5),ScaleTo::create(0.2, 1.0,1.0), NULL));
                }
                
                this->scheduleOnce(schedule_selector(Play_Scene_2::Name_Out_1), 1.0f);
            }
            else
            {
                CHECK_TMP=true;
            }
        }
    }
}

void Play_Scene_2::Name_Out_1(float dt)
{
    for (int i=0; i<MAX_CHAR; i++)
    {
        if ( Touch_Dot[i]->getTag()>1 )
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Crush_S.mp3");
            }
            
            Touch_Dot[i]->setPosition(Vec2(visibleSize.width/768*(500000),visibleSize.height/1024*(500000)));
            this->reorderChild(Char_Box[i], 10);
            
            auto J1 = JumpTo::create(1.0, Vec2(visibleSize.width/768*(RAND_FLOAT_VAL(0,768)),Char_Box[i]->getPositionY()-visibleSize.height/1024*(1024)), 500, 1);
            auto R1 = RotateBy::create(1.0, 360);
            auto SPW = Spawn::create(J1,R1, NULL);
            Char_Box[i]->runAction(SPW);
            
            Change_Posi[i]=false;
            
        }
        
        Touch_Dot[i]->setTag(1);
    }
    
    CHECK_TMP=true;
    COMP_NAME_1=true;
    
    if (COMP_NAME_1==true && COMP_NAME_2==true)
    {
        auto DT = DelayTime::create(1.0);
        auto S1 = ScaleTo::create(0.5, 1,1);
        Last_Text->runAction(Sequence::create(DT,S1, NULL));
        
        this->scheduleOnce(schedule_selector(Play_Scene_2::Voc_Mp3), 1.0f);
        this->scheduleOnce(schedule_selector(Play_Scene_2::LEVEL_COMPLETE), 2.0f);
    }
    else
    {
        this->scheduleOnce(schedule_selector(Play_Scene_2::TOUCH_RESUME), 1.0f);
    }
}

void Play_Scene_2::Name_2_Check(int N)
{
    for (int i=0; i<NAME_2_LNTH; i++)
    {
        if ( (STORE_ARRAY[i]==MATCH_ARRAY_2[i]) && (TAP_TMP==(NAME_2_LNTH-1)) )
        {
            N++;
            
            if (N==NAME_2_LNTH)
            {
                Play_Scene_2::TOUCH_PAUSE();
                
                CCLOG("Match 2");
                CHECK_TMP=false;
                
                if (MUSIC==1)
                {
                    SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_3.mp3");
                }
                
                Clean_Part=ParticleSystemQuad::create("Clear_Part.plist");
                Clean_Part->setPosition(Vec2(visibleSize.width/768*(384), visibleSize.height/1024*(512)));
                Clean_Part->setScaleX(scaleFactorx);
                Clean_Part->setScaleY(scaleFactory);
                this->addChild(Clean_Part,100);
                
                for (int i=0,j=NAME_1_LNTH; i<NAME_2_LNTH; i++)
                {
                    
                    Name_1_Show[j]->setString(StringUtils::format("%s",MATCH_ARRAY_2[i].c_str()));
                    Name_1_Show[j]->setOpacity(255);
                    Name_1_BBox[j]->setVisible(true);
                    Name_1_Show[j]->runAction(Sequence::create(ScaleTo::create(0.2, 1.5,1.5),ScaleTo::create(0.2, 1.0,1.0), NULL));
                    j++;
                }
                
                this->scheduleOnce(schedule_selector(Play_Scene_2::Name_Out_2), 1.0f);
            }
            else
            {
                CHECK_TMP=true;
            }
        }
    }
}

void Play_Scene_2::Name_Out_2(float dt)
{
    for (int i=0; i<MAX_CHAR; i++)
    {
        if ( Touch_Dot[i]->getTag()>1 )
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Crush_S.mp3");
            }
            
            Touch_Dot[i]->setPosition(Vec2(visibleSize.width/768*(500000),visibleSize.height/1024*(500000)));
            this->reorderChild(Char_Box[i], 10);
            
            auto J1 = JumpTo::create(1.0, Vec2(visibleSize.width/768*(RAND_FLOAT_VAL(0,768)),Char_Box[i]->getPositionY()-visibleSize.height/1024*(1024)), 500, 1);
            auto R1 = RotateBy::create(1.0, 360);
            auto SPW = Spawn::create(J1,R1, NULL);
            Char_Box[i]->runAction(SPW);
            
            Change_Posi[i]=false;
        }
        
        Touch_Dot[i]->setTag(1);
    }
    
    CHECK_TMP=true;
    COMP_NAME_2=true;
    
    if (COMP_NAME_1==true && COMP_NAME_2==true)
    {
        auto DT = DelayTime::create(1.0);
        auto S1 = ScaleTo::create(0.5, 1,1);
        Last_Text->runAction(Sequence::create(DT,S1, NULL));
        
        this->scheduleOnce(schedule_selector(Play_Scene_2::Voc_Mp3), 1.0f);
        this->scheduleOnce(schedule_selector(Play_Scene_2::LEVEL_COMPLETE), 2.0f);
    }
    else
    {
        this->scheduleOnce(schedule_selector(Play_Scene_2::TOUCH_RESUME), 1.0f);
    }
}

void Play_Scene_2::Voc_Mp3(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect(LT_MP3[MP3_ST].c_str());
    }
}

void Play_Scene_2::Change_Method()
{
    for (int i=(MAX_CHAR-1); i>2; i--)
    {
        if (Change_Posi[i]==false && Change_Posi[i-3]==true)
        {
            Change_Posi[i]=true;
            Change_Posi[i-3]=false;
            Char_Box[i-3]->setPosition(Vec2(Char_Box[i-3]->getPositionX(),Char_Box[i-3]->getPositionY()-visibleSize.height/1024*(168)));
            Touch_Dot[i-3]->setPosition(Vec2(Touch_Dot[i-3]->getPositionX(),Touch_Dot[i-3]->getPositionY()-visibleSize.height/1024*(168)));
            PSBLT_BOOL=false;
        }
        else if (Change_Posi[i]==false && Change_Posi[i-3]==false && (i==8 || i==7 || i==6))
        {
            Change_Posi[i]=true;
            Change_Posi[i-6]=false;
            Char_Box[i-6]->setPosition(Vec2(Char_Box[i-6]->getPositionX(),Char_Box[i-6]->getPositionY()-visibleSize.height/1024*(336)));
            Touch_Dot[i-6]->setPosition(Vec2(Touch_Dot[i-6]->getPositionX(),Touch_Dot[i-6]->getPositionY()-visibleSize.height/1024*(336)));
            PSBLT_BOOL=false;
        }
    }
}

void Play_Scene_2::Tap_Pause()
{
    Director::getInstance()->getEventDispatcher()->pauseEventListenersForTarget(this);
    IS_TOUCH=false;
}

void Play_Scene_2::Tap_Resume(float dt)
{
    Director::getInstance()->getEventDispatcher()->resumeEventListenersForTarget(this);
    IS_TOUCH=true;
    Hint_lbl->setString(StringUtils::format("%d",HINT_STORE));
}

void Play_Scene_2::Help_Popup_Show(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_7.mp3");
    }
    
    Help_Close->setTag(1);
    
    LC_BG->runAction(FadeIn::create(1.0));
    Help_Frame->runAction(EaseBounceInOut::create(ScaleTo::create(1.0, 1.0*scaleFactorx,1.0*scaleFactory)));
}
void Play_Scene_2::Help_Popup_Out(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_4.mp3");
    }
    
    Help_Close->setTag(2);
    
    LC_BG->runAction(FadeOut::create(1.0));
    Help_Frame->runAction(EaseBounceInOut::create(ScaleTo::create(1.0, 0*scaleFactorx,0*scaleFactory)));
    
    this->scheduleOnce(schedule_selector(Play_Scene_2::Tap_Resume), 1.0f);
}

void Play_Scene_2::Hint_Popup_Show(float dt)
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
void Play_Scene_2::Hint_Popup_Out(float dt)
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_4.mp3");
    }
    
    Hint_Yes->setTag(2);
    Hint_No->setTag(2);
    
    LC_BG->runAction(FadeOut::create(1.0));
    Hint_Frame->runAction(EaseBounceInOut::create(ScaleTo::create(1.0, 0*scaleFactorx,0*scaleFactory)));
    
    this->scheduleOnce(schedule_selector(Play_Scene_2::Tap_Resume), 1.0f);
}

void Play_Scene_2::TOUCH_PAUSE()
{
    Director::getInstance()->getEventDispatcher()->pauseEventListenersForTarget(this);
    IS_TOUCH=false;
}

void Play_Scene_2::TOUCH_RESUME(float dt)
{
    Director::getInstance()->getEventDispatcher()->resumeEventListenersForTarget(this);
    IS_TOUCH=true;
    CHECK_TMP=true;
    Hint_lbl->setString(StringUtils::format("%d",HINT_STORE));
    Play_Scene_2::Change_Method();
}

void Play_Scene_2::Show_Hint()
{
    if ((HINT_TMP_1+HINT_TMP_2)<MAX_CHAR)
    {
        HINT_STORE--;
        Hint_lbl->setString(StringUtils::format("%d",HINT_STORE));
        
        cocos2d::UserDefault::getInstance()->setIntegerForKey("HINT_STORE_KEY", HINT_STORE);
        cocos2d::UserDefault::getInstance()->flush();
        
        if (COMP_NAME_1==true)
        {
            HINT_TMP_1=NAME_1_LNTH;
        }
        if (COMP_NAME_2==true)
        {
            HINT_TMP_2=NAME_2_LNTH;
        }
        
        if (HINT_LOOP==true)
        {
            if (HINT_TMP_1<NAME_1_LNTH)
            {
                HINT_LOOP=false;
                Name_1_Show[HINT_TMP_1]->setString(StringUtils::format("%s",MATCH_ARRAY_1[HINT_TMP_1].c_str()));
                Name_1_Show[HINT_TMP_1]->setOpacity(255);
                Name_1_BBox[HINT_TMP_1]->setVisible(true);
                HINT_TMP_1++;
            }
            else
            {
                HINT_LOOP=true;
                Name_1_Show[NAME_1_LNTH+HINT_TMP_2]->setString(StringUtils::format("%s",MATCH_ARRAY_2[HINT_TMP_2].c_str()));
                Name_1_Show[NAME_1_LNTH+HINT_TMP_2]->setOpacity(255);
                Name_1_BBox[NAME_1_LNTH+HINT_TMP_2]->setVisible(true);
                HINT_TMP_2++;
            }
        }
        else
        {
            if (HINT_TMP_2<NAME_2_LNTH)
            {
                HINT_LOOP=true;
                Name_1_Show[NAME_1_LNTH+HINT_TMP_2]->setString(StringUtils::format("%s",MATCH_ARRAY_2[HINT_TMP_2].c_str()));
                Name_1_Show[NAME_1_LNTH+HINT_TMP_2]->setOpacity(255);
                Name_1_BBox[NAME_1_LNTH+HINT_TMP_2]->setVisible(true);
                HINT_TMP_2++;
            }
            else
            {
                HINT_LOOP=false;
                Name_1_Show[HINT_TMP_1]->setString(StringUtils::format("%s",MATCH_ARRAY_1[HINT_TMP_1].c_str()));
                Name_1_Show[HINT_TMP_1]->setOpacity(255);
                Name_1_BBox[HINT_TMP_1]->setVisible(true);
                HINT_TMP_1++;
            }
        }
    }
}

void Play_Scene_2::Choose_Posi(int M,int N)
{
    for (int i=0,j=384; i<=M; i++)
    {
        if (i==0)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j),visibleSize.height/1024*(870)));
        }
        else if (i==1)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-35),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j+35),visibleSize.height/1024*(870)));
        }
        else if (i==2)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-70),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j),visibleSize.height/1024*(870)));
            Taped_Box[2]->setPosition(Vec2(visibleSize.width/768*(j+70),visibleSize.height/1024*(870)));
        }
        else if (i==3)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-105),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j-35),visibleSize.height/1024*(870)));
            Taped_Box[2]->setPosition(Vec2(visibleSize.width/768*(j+35),visibleSize.height/1024*(870)));
            Taped_Box[3]->setPosition(Vec2(visibleSize.width/768*(j+105),visibleSize.height/1024*(870)));
        }
        else if (i==4)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-140),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j-70),visibleSize.height/1024*(870)));
            Taped_Box[2]->setPosition(Vec2(visibleSize.width/768*(j),visibleSize.height/1024*(870)));
            Taped_Box[3]->setPosition(Vec2(visibleSize.width/768*(j+70),visibleSize.height/1024*(870)));
            Taped_Box[4]->setPosition(Vec2(visibleSize.width/768*(j+140),visibleSize.height/1024*(870)));
        }
        else if (i==5)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-175),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j-105),visibleSize.height/1024*(870)));
            Taped_Box[2]->setPosition(Vec2(visibleSize.width/768*(j-35),visibleSize.height/1024*(870)));
            Taped_Box[3]->setPosition(Vec2(visibleSize.width/768*(j+35),visibleSize.height/1024*(870)));
            Taped_Box[4]->setPosition(Vec2(visibleSize.width/768*(j+105),visibleSize.height/1024*(870)));
            Taped_Box[5]->setPosition(Vec2(visibleSize.width/768*(j+175),visibleSize.height/1024*(870)));
        }
        else if (i==6)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-210),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j-140),visibleSize.height/1024*(870)));
            Taped_Box[2]->setPosition(Vec2(visibleSize.width/768*(j-70),visibleSize.height/1024*(870)));
            Taped_Box[3]->setPosition(Vec2(visibleSize.width/768*(j),visibleSize.height/1024*(870)));
            Taped_Box[4]->setPosition(Vec2(visibleSize.width/768*(j+70),visibleSize.height/1024*(870)));
            Taped_Box[5]->setPosition(Vec2(visibleSize.width/768*(j+140),visibleSize.height/1024*(870)));
            Taped_Box[6]->setPosition(Vec2(visibleSize.width/768*(j+210),visibleSize.height/1024*(870)));
        }
        else if (i==7)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-245),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j-175),visibleSize.height/1024*(870)));
            Taped_Box[2]->setPosition(Vec2(visibleSize.width/768*(j-105),visibleSize.height/1024*(870)));
            Taped_Box[3]->setPosition(Vec2(visibleSize.width/768*(j-35),visibleSize.height/1024*(870)));
            Taped_Box[4]->setPosition(Vec2(visibleSize.width/768*(j+35),visibleSize.height/1024*(870)));
            Taped_Box[5]->setPosition(Vec2(visibleSize.width/768*(j+105),visibleSize.height/1024*(870)));
            Taped_Box[6]->setPosition(Vec2(visibleSize.width/768*(j+175),visibleSize.height/1024*(870)));
            Taped_Box[7]->setPosition(Vec2(visibleSize.width/768*(j+245),visibleSize.height/1024*(870)));
        }
        else if (i==8)
        {
            Taped_Box[0]->setPosition(Vec2(visibleSize.width/768*(j-280),visibleSize.height/1024*(870)));
            Taped_Box[1]->setPosition(Vec2(visibleSize.width/768*(j-210),visibleSize.height/1024*(870)));
            Taped_Box[2]->setPosition(Vec2(visibleSize.width/768*(j-140),visibleSize.height/1024*(870)));
            Taped_Box[3]->setPosition(Vec2(visibleSize.width/768*(j-70),visibleSize.height/1024*(870)));
            Taped_Box[4]->setPosition(Vec2(visibleSize.width/768*(j),visibleSize.height/1024*(870)));
            Taped_Box[5]->setPosition(Vec2(visibleSize.width/768*(j+70),visibleSize.height/1024*(870)));
            Taped_Box[6]->setPosition(Vec2(visibleSize.width/768*(j+140),visibleSize.height/1024*(870)));
            Taped_Box[7]->setPosition(Vec2(visibleSize.width/768*(j+210),visibleSize.height/1024*(870)));
            Taped_Box[8]->setPosition(Vec2(visibleSize.width/768*(j+280),visibleSize.height/1024*(870)));
        }
        
        if (N==0)
        {
            Taped_Box[M]->setVisible(true);
        }
        else
        {
            Taped_Box[M+1]->setVisible(false);
        }
        
    }
}

void Play_Scene_2::Posibility_Check(int A)
{
    if (A==0)
    {
        Touch_Bool[1]=1;
        Touch_Bool[3]=1;
        Touch_Bool[4]=1;
        
        Touch_Bool[2]=0;
        Touch_Bool[5]=0;
        Touch_Bool[6]=0;
        Touch_Bool[7]=0;
        Touch_Bool[8]=0;
    }
    else if (A==1)
    {
        Touch_Bool[0]=1;
        Touch_Bool[2]=1;
        Touch_Bool[4]=1;
        Touch_Bool[3]=1;
        Touch_Bool[5]=1;
        
        Touch_Bool[6]=0;
        Touch_Bool[7]=0;
        Touch_Bool[8]=0;
    }
    else if (A==2)
    {
        Touch_Bool[1]=1;
        Touch_Bool[4]=1;
        Touch_Bool[5]=1;
        
        Touch_Bool[0]=0;
        Touch_Bool[3]=0;
        Touch_Bool[6]=0;
        Touch_Bool[7]=0;
        Touch_Bool[8]=0;
    }
    else if (A==3)
    {
        Touch_Bool[0]=1;
        Touch_Bool[1]=1;
        Touch_Bool[4]=1;
        Touch_Bool[6]=1;
        Touch_Bool[7]=1;
        
        Touch_Bool[2]=0;
        Touch_Bool[5]=0;
        Touch_Bool[8]=0;
    }
    else if (A==4)
    {
        Touch_Bool[0]=1;
        Touch_Bool[1]=1;
        Touch_Bool[2]=1;
        Touch_Bool[3]=1;
        Touch_Bool[5]=1;
        Touch_Bool[6]=1;
        Touch_Bool[7]=1;
        Touch_Bool[8]=1;
    }
    else if (A==5)
    {
        Touch_Bool[1]=1;
        Touch_Bool[2]=1;
        Touch_Bool[4]=1;
        Touch_Bool[7]=1;
        Touch_Bool[8]=1;
        
        Touch_Bool[0]=0;
        Touch_Bool[3]=0;
        Touch_Bool[6]=0;
    }
    else if (A==6)
    {
        Touch_Bool[3]=1;
        Touch_Bool[4]=1;
        Touch_Bool[7]=1;
        
        Touch_Bool[0]=0;
        Touch_Bool[1]=0;
        Touch_Bool[2]=0;
        Touch_Bool[5]=0;
        Touch_Bool[8]=0;
    }
    else if (A==7)
    {
        Touch_Bool[3]=1;
        Touch_Bool[4]=1;
        Touch_Bool[5]=1;
        Touch_Bool[6]=1;
        Touch_Bool[8]=1;
        
        Touch_Bool[0]=0;
        Touch_Bool[1]=0;
        Touch_Bool[2]=0;
    }
    else if (A==8)
    {
        Touch_Bool[4]=1;
        Touch_Bool[5]=1;
        Touch_Bool[7]=1;
        
        Touch_Bool[0]=0;
        Touch_Bool[1]=0;
        Touch_Bool[2]=0;
        Touch_Bool[3]=0;
        Touch_Bool[6]=0;
    }
}

void Play_Scene_2::LEVEL_COMPLETE(float dt)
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
    
    
    if (SELECTED_MODE==2)
    {
        if ( (SELECTED_LEVEL==STORE_2) && (STORE_2<MAX_CATEGORY) )
        {
            STORE_2++;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_2_KEY", STORE_2);
            cocos2d::UserDefault::getInstance()->flush();
        }
        else if ( STORE_2==MAX_CATEGORY )
        {
            STAR_L2=1;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L2_KEY", STAR_L2);
            cocos2d::UserDefault::getInstance()->flush();
        }
    }
    else if (SELECTED_MODE==3)
    {
        if ( (SELECTED_LEVEL==STORE_3) && (STORE_3<MAX_CATEGORY) )
        {
            STORE_3++;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_3_KEY", STORE_3);
            cocos2d::UserDefault::getInstance()->flush();
        }
        else if ( STORE_3==MAX_CATEGORY )
        {
            STAR_L3=1;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L3_KEY", STAR_L3);
            cocos2d::UserDefault::getInstance()->flush();
        }
    }
    else if (SELECTED_MODE==4)
    {
        if ( (SELECTED_LEVEL==STORE_4) && (STORE_4<MAX_CATEGORY) )
        {
            STORE_4++;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_4_KEY", STORE_4);
            cocos2d::UserDefault::getInstance()->flush();
        }
        else if ( STORE_4==MAX_CATEGORY )
        {
            STAR_L4=1;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L4_KEY", STAR_L4);
            cocos2d::UserDefault::getInstance()->flush();
        }
    }
    else if (SELECTED_MODE==5)
    {
        if ( (SELECTED_LEVEL==STORE_5) && (STORE_5<MAX_CATEGORY) )
        {
            STORE_5++;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_5_KEY", STORE_5);
            cocos2d::UserDefault::getInstance()->flush();
        }
        else if ( STORE_5==MAX_CATEGORY )
        {
            STAR_L5=1;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L5_KEY", STAR_L5);
            cocos2d::UserDefault::getInstance()->flush();
        }
    }
    else if (SELECTED_MODE==6)
    {
        if ( (SELECTED_LEVEL==STORE_6) && (STORE_6<MAX_CATEGORY) )
        {
            STORE_6++;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_6_KEY", STORE_6);
            cocos2d::UserDefault::getInstance()->flush();
        }
        else if ( STORE_6==MAX_CATEGORY )
        {
            STAR_L6=1;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L6_KEY", STAR_L6);
            cocos2d::UserDefault::getInstance()->flush();
        }
    }
    else if (SELECTED_MODE==7)
    {
        if ( (SELECTED_LEVEL==STORE_7) && (STORE_7<MAX_CATEGORY) )
        {
            STORE_7++;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_7_KEY", STORE_7);
            cocos2d::UserDefault::getInstance()->flush();
        }
        else if ( STORE_7==MAX_CATEGORY )
        {
            STAR_L7=1;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L7_KEY", STAR_L7);
            cocos2d::UserDefault::getInstance()->flush();
        }
    }
    else if (SELECTED_MODE==8)
    {
        if ( (SELECTED_LEVEL==STORE_8) && (STORE_8<MAX_CATEGORY) )
        {
            STORE_8++;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STORE_8_KEY", STORE_8);
            cocos2d::UserDefault::getInstance()->flush();
        }
        else if ( STORE_8==MAX_CATEGORY )
        {
            STAR_L8=1;
            cocos2d::UserDefault::getInstance()->setIntegerForKey("STAR_L8_KEY", STAR_L8);
            cocos2d::UserDefault::getInstance()->flush();
        }
    }
    
    
    this->scheduleOnce(schedule_selector(Play_Scene_2::STAR_Show), 1.0f);
}

void Play_Scene_2::STAR_Show(float dt)
{
    Comp_Part=ParticleSystemQuad::create("LC_Part.plist");
    Comp_Part->setPosition(Vec2(visibleSize.width/768*384, visibleSize.height/1024*512));
    Comp_Part->setScaleX(scaleFactorx);
    Comp_Part->setScaleY(scaleFactory);
    this->addChild(Comp_Part,9);
    
    if (MOVE_COUNT>0 && MOVE_COUNT<5)
    {
        CCLOG("3 Star");
        
        Play_Scene_2::STAR_Act(LC_Star[1],0,3);
        Play_Scene_2::STAR_Act(LC_Star[2],0.5,3);
        Play_Scene_2::STAR_Act(LC_Star[3],1.0,3);
        
        this->schedule(SEL_SCHEDULE(&Play_Scene_2::LC_MP3), 0.5, 2, 0);
        this->scheduleOnce(schedule_selector(Play_Scene_2::Stop_Star_Mp3), 1.5f);
    }
    else if (MOVE_COUNT>=5 && MOVE_COUNT<10)
    {
        CCLOG("2 Star");
        Play_Scene_2::STAR_Act(LC_Star[1],0,2);
        Play_Scene_2::STAR_Act(LC_Star[2],0.5,2);
        
        this->schedule(SEL_SCHEDULE(&Play_Scene_2::LC_MP3), 0.5, 1, 0);
        this->scheduleOnce(schedule_selector(Play_Scene_2::Stop_Star_Mp3), 1.0f);
    }
    else if (MOVE_COUNT>=10)
    {
        CCLOG("1 Star");
        Play_Scene_2::STAR_Act(LC_Star[1],0,1);
        
        this->schedule(SEL_SCHEDULE(&Play_Scene_2::LC_MP3), 0.5, 0, 0);
        this->scheduleOnce(schedule_selector(Play_Scene_2::Stop_Star_Mp3), 0.5f);
    }
}

void Play_Scene_2::LC_MP3()
{
    if (MUSIC==1)
    {
        SimpleAudioEngine::getInstance()->playEffect("Tap_10.mp3");
    }
}

void Play_Scene_2::Stop_Star_Mp3(float dt)
{
    LOAD_ADD1++;
    if (LOAD_ADD1==2)
    {
        AdCall_Jni::showFullScreenAd();
        LOAD_ADD1=0;
    }
}

void Play_Scene_2::STAR_Act(Sprite *S,float F,int N)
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


bool Play_Scene_2::onTouchBegan(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    if (IS_TOUCH==true)
    {
        
        if (Hint_BTN->getBoundingBox().containsPoint(locationPoint) && Hint_BTN->getTag()==1)
        {
            if (MUSIC==1)
            {
                SimpleAudioEngine::getInstance()->playEffect("Sparkle_S_6.mp3");
            }
            
            if ((HINT_TMP_1+HINT_TMP_2)==(MAX_CHAR-1))
            {
                Hint_BTN->setTag(2);
            }
            
            Hint_BTN->runAction(Sequence::create(ScaleTo::create(0.2, 0.8*scaleFactorx,0.8*scaleFactory),
                                                 ScaleTo::create(0.2, 1.0*scaleFactorx,1.0*scaleFactory),NULL));
            
            if (HINT_STORE<=0)
            {
                Play_Scene_2::Tap_Pause();
                this->scheduleOnce(schedule_selector(Play_Scene_2::Hint_Popup_Show), 0.5f);
            }
            else
            {
                Play_Scene_2::Show_Hint();
            }
        }
        
        for (int i=0; i<MAX_CHAR; i++)
        {
            if ((Touch_Dot[i]->getBoundingBox().containsPoint(locationPoint)) && (Touch_Dot[i]->getTag()==1) && (Touch_Bool[i]==1))
            {
                if (MUSIC==1)
                {
                    SimpleAudioEngine::getInstance()->playEffect("Tap_2.mp3");
                }
                
                if (PSBLT_BOOL==true)
                {
                    Play_Scene_2::Posibility_Check(i);
                }
                
                Touch_Dot[i]->setTag(2);
                Char_Box[i]->setOpacity(150);
                
                MOVE_COUNT++;
                Taped_Char[TAP_TMP]->setString(StringUtils::format("%s",CHAR_ARRAY[i].c_str()));
                Play_Scene_2::Choose_Posi(TAP_TMP,0);
                
                STORE_ARRAY[TAP_TMP]=CHAR_ARRAY[i].c_str();
                ITEM_MOVE=1;
            }
        }
        
    }
    
    return true;
}

#pragma mark - ======== Touch Move

void Play_Scene_2::onTouchMoved(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    if (IS_TOUCH==true && ITEM_MOVE==1)
    {
        for (int i=0,j=0; i<MAX_CHAR; i++)
        {
            if ((Touch_Dot[i]->getBoundingBox().containsPoint(locationPoint)) && (Touch_Dot[i]->getTag()==1) && (Touch_Bool[i]==1))
            {
                while (j<MAX_CHAR)
                {
                    if (Touch_Dot[j]->getTag()==2)
                    {
                        Touch_Dot[j]->setTag(3);
                    }
                    else if (Touch_Dot[j]->getTag()==3)
                    {
                        Touch_Dot[j]->setTag(4);
                    }
                    else if (Touch_Dot[j]->getTag()==4)
                    {
                        Touch_Dot[j]->setTag(5);
                    }
                    
                    j++;
                }
                
                if (PSBLT_BOOL==true)
                {
                    Play_Scene_2::Posibility_Check(i);
                }
                
                Touch_Dot[i]->setTag(2);
                Char_Box[i]->setOpacity(150);
                
                if (TAP_TMP<MAX_CHAR)
                {
                    if (MUSIC==1)
                    {
                        SimpleAudioEngine::getInstance()->playEffect("Tap_2.mp3");
                    }
                    
                    TAP_TMP++;
                    Taped_Char[TAP_TMP]->setString(StringUtils::format("%s",CHAR_ARRAY[i].c_str()));
                    Play_Scene_2::Choose_Posi(TAP_TMP,0);
                    
                    STORE_ARRAY[TAP_TMP]=CHAR_ARRAY[i].c_str();
                }
                
            }
            else if ( (Touch_Dot[i]->getBoundingBox().containsPoint(locationPoint)) && (Touch_Dot[i]->getTag()==3) && (Touch_Bool[i]==1) )
            {
                while (j<MAX_CHAR)
                {
                    if (Touch_Dot[j]->getTag()==2)
                    {
                        Touch_Dot[j]->setTag(1);
                        Char_Box[j]->setOpacity(255);
                    }
                    else if (Touch_Dot[j]->getTag()==4)
                    {
                        Touch_Dot[j]->setTag(3);
                        Char_Box[j]->setOpacity(150);
                    }
                    else if (Touch_Dot[j]->getTag()==5)
                    {
                        Touch_Dot[j]->setTag(4);
                        Char_Box[j]->setOpacity(150);
                    }
                    
                    j++;
                }
                
                if (PSBLT_BOOL==true)
                {
                    Play_Scene_2::Posibility_Check(i);
                }
                
                if (MUSIC==1)
                {
                    SimpleAudioEngine::getInstance()->playEffect("Tap_2.mp3");
                }
                
                Touch_Dot[i]->setTag(2);
                Char_Box[i]->setOpacity(150);
                
                TAP_TMP--;
                Taped_Char[TAP_TMP+1]->setString(StringUtils::format("%s",CHAR_ARRAY[i].c_str()));
                Play_Scene_2::Choose_Posi(TAP_TMP,1);
                
                STORE_ARRAY[TAP_TMP+1].erase();
            }
        }
    }
}

#pragma mark - ======== Touch Ended

void Play_Scene_2::onTouchEnded(Touch* touch, Event* event)
{
    locationPoint = touch->getLocationInView();
    locationPoint = Director::getInstance()->convertToGL(locationPoint);
    locationPoint = convertToNodeSpace(locationPoint);
    
    //    CCLOG("X==>%f,Y==%f",locationPoint.x,locationPoint.y);
    
    ITEM_MOVE=0;
    
    if (IS_TOUCH==true)
    {
        for (int i=0; i<MAX_CHAR; i++)
        {
            if (COMP_NAME_1==false)
            {
                Play_Scene_2::Name_1_Check(0);
            }
            if (COMP_NAME_2==false)
            {
                Play_Scene_2::Name_2_Check(0);
            }
            if (CHECK_TMP==true)
            {
                Touch_Dot[i]->setTag(1);
            }
            
            Char_Box[i]->setOpacity(255);
            
            Taped_Box[i]->setVisible(false);
            Taped_Char[i]->setString("");
            Touch_Bool[i]=1;
            
            TAP_TMP=0;
            STORE_ARRAY.clear();
        }
    }
    
}


