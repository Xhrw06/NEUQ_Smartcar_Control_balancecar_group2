/*  简介：菜单使用链表结构，具有高亮箭头显示选择项，简单明了,
    可修改性和拓展性极强，主要为显示、按键操作处理逻辑
    提交人：成型2401张胡杨*/

#include "NEUQ_lib_include.h"
#include <stdlib.h>
#include "Menu.h"

void Motor_start(void);
void Motor_stop(void);
uint8_t Edit_Mode_Flag = Normal_Mode;
Menu *current = NULL;   //当前
Menu *selected = NULL;  //选择项
uint8_t Menu_Level = 0; //菜单层级
uint8_t NeedToDraw_Flag = Need;//菜单更新才绘制
uint8_t Count_MenuFPSContral = 0;//控制菜单刷新率的，在PIT里调控NeedToDraw_Flag
uint8_t Count_MenuKeyContral = 0;//控制按键操作更新的，
/*
    功能：先建立菜单节点，可在其中修改菜单组成
        再连接节点，构建菜单结构
    参数：无
*/
void Create_Menu(void)  
{
    //根菜单显示
    static Menu Root_Menu = {
        "Main Menu",Normal_Item,NULL,0,0,
        0,NULL,NULL,NULL,NULL,NULL
    };
    
    //PID参数控制项
    static Menu PID_Menu = {
        "PIDSetting",Normal_Item,NULL,0,0,
        0,NULL,&Root_Menu,NULL,NULL,NULL
    };

    //电机控制
    static Menu Motor_Menu = {
        "MotorSetting",Normal_Item,NULL,0,0,
        0,NULL,&Root_Menu,NULL,NULL,NULL
    };

    //PID参数调节目录
    static Menu Kp_Menu = {
        "Kp:",Show_Param,&Targetspeed,1,0,
        0.05,NULL,&PID_Menu,NULL,NULL,NULL
    };
    static Menu Ki_Menu = {
        "Ki:",Show_Param,&Targetspeed,1,0,
        0.04,NULL,&PID_Menu,NULL,NULL,NULL
    };
    static Menu Kd_Menu = {
        "Kd:",Show_Param,&Targetspeed,1,0,
        0.02,NULL,&PID_Menu,NULL,NULL,NULL
    };
    static Menu Target_Menu = {
        "Target:",Show_Param,&Targetspeed,1,0,
        50,NULL,&PID_Menu,NULL,NULL,NULL
    };
    static Menu PIDBack_Menu = {
        "Back",Show_Function,NULL,1,0,
        0.00,Menu_Back,&PID_Menu,NULL,NULL,NULL
    };

    //电机启停目录
    static Menu MotorStart_Menu = {
        "Start",Show_Function,NULL,0,0,
        0,Motor_start,&Motor_Menu,NULL,NULL,NULL
    };
    static Menu MotorStop_Menu = {
        "Stop",Show_Function,NULL,0,0,
        0,Motor_stop,&Motor_Menu,NULL,NULL,NULL
    };
    static Menu MotorBack_Menu = {
        "Back",Show_Function,NULL,0,0,
        0,Menu_Back,&Motor_Menu,NULL,NULL,NULL
    };


    //根据上面的节点补充节点连接关系
    Root_Menu.parent = NULL;
    Root_Menu.child = &PID_Menu;
    PID_Menu.next = &Motor_Menu;
    PID_Menu.child = &Kp_Menu;
    PID_Menu.previous = NULL;
    PID_Menu.parent = &Root_Menu;

    Kp_Menu.next = &Ki_Menu;
    Ki_Menu.next = &Kd_Menu;
    Kd_Menu.next = &Target_Menu;
    Target_Menu.next = &PIDBack_Menu;
    PIDBack_Menu.next = NULL;

    PIDBack_Menu.previous = &Target_Menu;
    Target_Menu.previous = &Kd_Menu;
    Kd_Menu.previous = &Ki_Menu;
    Ki_Menu.previous = &Kp_Menu;
    Kp_Menu.previous = NULL;

    Motor_Menu.previous = &PID_Menu;
    Motor_Menu.next = NULL;
    Motor_Menu.child = &MotorStart_Menu;
    Motor_Menu.parent = &Root_Menu;

    MotorStart_Menu.next = &MotorStop_Menu;
    MotorStop_Menu.next = &MotorBack_Menu;
    MotorBack_Menu.next = NULL;

    MotorStart_Menu.previous = NULL;
    MotorStop_Menu.previous = &MotorStart_Menu;
    MotorBack_Menu.previous = &MotorStop_Menu;

    //初始化当前菜单和选中项
    current = &Root_Menu;
    selected = Root_Menu.child;
}

/*
    参数：箭头开始的y轴坐标
    参数：箭头的可视性
*/
void Draw_Arrow(uint8_t y,uint8_t visibility)
{
    if (visibility == visible)
    {
        NEUQ_LCD200_DrawLine(15, y + 6, 20, y + 12);
        NEUQ_LCD200_DrawLine(20, y + 12, 15, y + 18);
        NEUQ_LCD200_DrawLine(15, y + 6, 15, y + 18);
    }
    else {
        NEUQ_LCD200_ClearRect(15,y,10,20);
    }
}

void Display_Menu(void)
{
    //先判断是否需要绘制，不需要就返回
    if (NeedToDraw_Flag == NotNeed){
        return;
    }
    NEUQ_LCD200_Clear();
    NEUQ_LCD200_DisplayString(10,10,current->name);//显示标题
    NEUQ_LCD200_DrawLine(10,30,230,30);
    // 测试屏幕用
    // NeedToDraw_Flag = NotNeed;
    Menu *Item = current->child;//起始于当前第一个子项
    uint8_t cursor_y = 40;
    //编辑模式的特殊显示
        if (Edit_Mode_Flag == Edit_Mode) 
        {
            char title[30];
            sprintf(title, "%s Edit Mode", current->name);
            NEUQ_LCD200_DisplayString(10,10,title);
        } 
        else 
        {
            NEUQ_LCD200_DisplayString(10,10,current->name);
        }
    while (Item != NULL)
    {
        if (Item == selected)
        {
            Draw_Arrow(cursor_y,visible);
        }
        else{
            Draw_Arrow(cursor_y,invisible);
        }
        NEUQ_LCD200_DisplayString(30,cursor_y,Item->name);
        //显示参数值
        if (Item->menu_type == Show_Param
            && Item->param_value != NULL)//防止空指针出事
        {
            char ValueStr[30];
            sprintf(ValueStr,"%.2f",*(Item->param_value));
            NEUQ_LCD200_DisplayString(150,cursor_y,ValueStr);
        }
        
        cursor_y += 25;//显示完一项继续向下显示
        Item = Item->next;//遍历所有链表节点
        if (cursor_y >= 300)//防止溢出屏幕
        {
            break;
        }

    }
    NeedToDraw_Flag = NotNeed;//绘制完成，暂时关闭绘制节约cpu
}

// 同级菜单向上
void Menu_Up(void)
{
    if (Edit_Mode_Flag == Edit_Mode) 
    {
        // 编辑模式调参
        if (selected->menu_type == Show_Param && selected->param_value != NULL) 
        {
            float new_value = *(selected->param_value) + selected->step;
            *(selected->param_value) = new_value;
            NeedToDraw_Flag = Need;
        }
    }
    else{
        // 添加安全性检查
        if (selected != NULL && selected->previous != NULL)
        {
            selected = selected->previous;
            NeedToDraw_Flag = Need;
        }
    }
}

// 同级菜单向下
void Menu_Down(void)
{
    if (Edit_Mode_Flag == Edit_Mode) 
    {
        // 编辑模式调参
        if (selected->menu_type == Show_Param && selected->param_value != NULL) 
        {
            float new_value = *(selected->param_value) - selected->step;
            *(selected->param_value) = new_value;
            NeedToDraw_Flag = Need;
        }
    }
    else
    {
        if (selected->next != NULL && selected != NULL)
        {
            selected = selected->next;
            NeedToDraw_Flag = Need;
        }
        
    }
    
}

// 菜单进入
void Menu_Go(void)
{   
    //编辑模式下退出编辑模式
    if (Edit_Mode_Flag == Edit_Mode) {
        Edit_Mode_Flag = Normal_Mode;
        NeedToDraw_Flag = Need;
        return;
    }

    //普通菜单项进入子菜单
    if (selected->menu_type == Normal_Item)
    {
        current = selected;
        selected = selected->child;
        Menu_Level++;
        NeedToDraw_Flag = Need;
    }
    //正常模式进入编辑模式
    else if (selected->menu_type == Show_Param)
    {
        Edit_Mode_Flag = Edit_Mode;
        NeedToDraw_Flag = Need;    
    }

    //功能函数
    else if (selected->menu_type == Show_Function)
    {
        if (selected->function != NULL)
        {
            selected->function();
            NeedToDraw_Flag = Need;
        }
    }
    
}

// 菜单返回上级或编辑
void Menu_Back(void)
{
    if (Edit_Mode_Flag == Edit_Mode) 
    {
        Edit_Mode_Flag = Normal_Mode;
        NeedToDraw_Flag = Need;
        return;
    }
    else{
        if (current->parent != NULL)
        {
            current = current->parent;
            selected = current->child;//选中父菜单的第一个子项
            Menu_Level--;
            NeedToDraw_Flag = Need;
        }
    }
    
}

// 用于控制屏幕刷新率，更新按键事件
void pit1_callback1(void)
{   
    // pit1_callback2();//按键检测中断
    Count_MenuKeyContral++;
    Count_MenuFPSContral++;
    if (Count_MenuFPSContral >= 1000) //超低刷1HZ，节约性能，也防止显示出现错误
    {
        Count_MenuFPSContral = 0;//计数清零
        NeedToDraw_Flag = Need;//更新标志位
    }
    if (Count_MenuKeyContral >= 100) //每隔10ms检测按键对菜单的操作
    {
        Count_MenuKeyContral = 0;
        if (Key_state.Key1_State == Pressed)//向上
        {
            Menu_Back();
            Key_state.Key1_State = Not_Press;
        }
        else if (Key_state.Key2_State == Pressed)//向下
        {
            Menu_Down();
            Key_state.Key2_State = Not_Press;
        }
        else if (Key_state.Key3_State == Pressed)//前进
        {
            Menu_Go();
            Key_state.Key3_State = Not_Press;
        }
        else if (Key_state.Key4_State == Pressed)//功能待定
        {
            Menu_Up();
            Key_state.Key4_State = Not_Press;
        }
    }
}