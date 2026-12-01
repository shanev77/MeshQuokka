#pragma once
#include "UITask.h"
class NotificationsScreen : public Screen {
public:
  NotificationsScreen(UITask& u):Screen(u){}
  void enter() override { _detail=false;_confirm=false;_sel=_top=_line=0;_selected=0; }
  void draw() override;
  bool key(uint8_t k) override;
  bool nav(NavEvent e) override;
  bool touch(const TouchEvent& e) override;
private:
  int _sel=0,_top=0,_line=0,_drag=0;
  uint32_t _selected=0;
  bool _detail=false,_confirm=false;
  NotificationEntry _snapshot={};
  void open();
  void clear();
  void move(int delta);
  void date(char* out,size_t len,const NotificationEntry& e);
};
