#ifndef __MENU_H
#define __MENU_H

extern uint8_t Count_MenuFPSContral;
extern uint8_t NeedToDraw_Flag;

/*菜单功能类型*/
enum menu_type{
    Show_Param = 0,   //显示参数
    Show_Function = 1,//显示功能
    Normal_Item = 2   //可进入下一级的普通菜单项
};

/*编辑模式*/
enum EditMode{
    Normal_Mode = 0,   //正常导航模式
    Edit_Mode = 1      //参数编辑模式
};
extern uint8_t Edit_Mode_Flag;  // 参数编辑模式标志

/*菜单项的箭头是否可视*/
enum Visual{
    visible = 1,
    invisible = 0
};

/*绘制标志位，防止图像无变化时频繁绘制浪费算力*/
enum NeedToDraw{
    Need = 1,NotNeed = 0
};

typedef struct Menu {
    char* name;
    /*menu_type:区分菜单是显示功能的还是显示参数的*/
    int8_t menu_type;//菜单类型标志
    float *param_value;//参数值
    float min_param;//参数最大值
    float max_param;//参数最小值
    float step;//参数调整的步长
    void (*function)(void);//功能菜单指针

    /*链表菜单构造*/
    struct Menu *parent;
    struct Menu *child;
    struct Menu *next;
    struct Menu *previous;
} Menu;
void Create_Menu(void);
void Display_Menu(void);
void Menu_Up(void);
void Menu_Down(void);
void Menu_Go(void);
void Menu_Back(void);
void pit1_callback1(void);
#endif