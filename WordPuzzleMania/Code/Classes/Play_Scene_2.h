//
//  Play_Scene_2.h
//  Make My Barbie
//
//  Created by Mehul on 02/03/15.
//
//

#ifndef __Make_My_Barbie__Play_Scene_2__
#define __Make_My_Barbie__Play_Scene_2__

#include <stdio.h>
#include <iostream>
#include "cocos2d.h"

class Play_Scene_2 : public cocos2d::Layer
{
public:
    // Here's a difference. Method 'init' in cocos2d-x returns bool, instead of returning 'id' in cocos2d-iphone
    virtual bool init();
    
    // there's no 'id' in cpp, so we recommend returning the class instance pointer
    static cocos2d::Scene* createScene();
    
    cocos2d::Point locationPoint;
    cocos2d::Size visibleSize;
    
    float scaleFactorx;
    float scaleFactory;
    
    bool IS_TOUCH;
    int ITEM_MOVE;
    
    int MAX_CHAR;
    int MOVE_COUNT;
    
    bool COMP_NAME_1;
    bool COMP_NAME_2;
    
    std::vector<std::string> CHAR_ARRAY;
    std::vector<std::string> STORE_ARRAY;
    std::vector<std::string> MATCH_ARRAY_1;
    std::vector<std::string> MATCH_ARRAY_2;
    
    //////////////////////////////////////////////////
    
    cocos2d::Sprite *BG;
    cocos2d::Sprite *BG_frame;
    
    ui::Button *Back_BTN;
    ui::Button *Replay_BTN;
    ui::Button *Shop_BTN;
    ui::Button *Help_BTN;
    
    cocos2d::Sprite *Hint_BTN;
    cocos2d::Label *Hint_lbl;
    int HINT_TMP_1;
    int HINT_TMP_2;
    bool HINT_LOOP;
    bool CHECK_TMP;
    
    cocos2d::Label *LC_Moves;
    
    cocos2d::Sprite *Char_Box[10];
    cocos2d::Sprite *Touch_Dot[10];
    cocos2d::Sprite *Taped_Box[10];
    cocos2d::Sprite *Name_1_Box[10];
    cocos2d::Sprite *Name_1_BBox[10];
    
    cocos2d::Label *Alphabet[10];
    cocos2d::Label *Name_1_Show[10];
    cocos2d::Label *Taped_Char[10];
    
    int NAME_X;
    int TAP_TMP;
    
    void update(float dt);
    static bool reward;
    
    std::string CHAR_IS;
    std::string NAME_1;
    std::string NAME_2;
    int NAME_1_LNTH;
    int NAME_2_LNTH;
    
    ValueMap PD_1;
    ValueMap VM_1;
    ValueMap VM_2;
    ValueMap VM_3;
    ValueVector Arr_Set;
    ValueVector Sub_Arr;
    
    void Divide_Show(std::string STR);
    void Divide_Name_1(std::string STR);
    void Divide_Name_2(std::string STR);
    
    void Name_1_Check(int N);
    void Name_2_Check(int N);
    
    void Choose_Posi(int M,int N);
    void Name_Out_1(float dt);
    void Name_Out_2(float dt);
    void Show_Hint();
    
    int Touch_Bool[9];
    bool Change_Posi[9];
    void Posibility_Check(int A);
    void Change_Method();
    
    bool PSBLT_BOOL;
    void LC_MP3();
    
    
    //-----======================
    
    cocos2d::ParticleSystemQuad *Comp_Part;
    cocos2d::ParticleSystemQuad *Clean_Part;
    
    cocos2d::Label *Best_lvl;
    ui::Text *Last_Text;
    std::vector<std::string> LT_STR;
    std::vector<std::string> LT_MP3;
    
    void LEVEL_COMPLETE(float dt);
    cocos2d::Sprite *LC_BG;
    cocos2d::Sprite *LC_Frame;
    ui::Button *LC_Home;
    ui::Button *LC_Replay;
    ui::Button *LC_Next;
    
    cocos2d::Sprite *LC_BStar[4];
    cocos2d::Sprite *LC_Star[4];
    void STAR_Show(float dt);
    void STAR_Act(Sprite *S,float F,int N);
    void Stop_Star_Mp3(float dt);
    int MP3_ST;
    void Voc_Mp3(float dt);
    
    cocos2d::Sprite *Help_Frame;
    ui::Button *Help_Close;
    void Help_Popup_Show(float dt);
    void Help_Popup_Out(float dt);
    
    cocos2d::Sprite *Hint_Frame;
    ui::Button *Hint_Yes;
    ui::Button *Hint_No;
    void Hint_Popup_Show(float dt);
    void Hint_Popup_Out(float dt);
    
    void TOUCH_PAUSE();
    void TOUCH_RESUME(float dt);
    void Tap_Pause();
    void Tap_Resume(float dt);
    
    /////////////////////////////////////////////////
    void onKeyReleased(EventKeyboard::KeyCode keyCode, Event* event);
    virtual bool onTouchBegan(cocos2d::Touch*, cocos2d::Event*);
    virtual void onTouchEnded(cocos2d::Touch*, cocos2d::Event*);
    virtual void onTouchMoved(cocos2d::Touch*, cocos2d::Event*);
    CREATE_FUNC(Play_Scene_2);
    
private:
    cocos2d::Vect getAnimation(const char *format, int count);
    
};

#endif /* defined(__Make_My_Barbie__Play_Scene_2__) */
