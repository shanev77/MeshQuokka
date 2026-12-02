#include "NotificationsScreen.h"
#include <RTClib.h>
#include <string.h>
static void button(GFXcanvas16& c,int x,int y,int w,const char* text) {
  setContentFont(c,false);
  c.fillRoundRect(x,y,w,20,4,C_ACCENT_DK);c.setTextColor(0xffff);
  c.setCursor(x+(w-strlen(text)*6)/2,y+6);c.print(text);
}
void NotificationsScreen::date(char* out,size_t len,const NotificationEntry& e) {
  if(e.epoch<1000000000UL) {snprintf(out,len,"Clock unset - uptime %lus",(unsigned long)e.uptime);return;}
  DateTime d(e.epoch+int32_t(ui.set.tz_offset)*3600);
  snprintf(out,len,"%02u/%02u/%04u %02u:%02u:%02u",d.day(),d.month(),d.year(),d.hour(),d.minute(),d.second());
}
void NotificationsScreen::open() {
  const auto* e=ui.notifications.at(_sel);if(!e)return;
  _snapshot=*e;_detail=true;_line=0;_selected=e->sequence;
}
void NotificationsScreen::clear() {
  if(ui.notifications.clear()) {_sel=_top=0;_selected=0;ui.toast("Notifications cleared",C_GREEN);}
  else ui.toast("Could not clear saved notifications",C_RED);
  _confirm=false;
}
void NotificationsScreen::move(int delta) {
  if(_confirm)return;
  if(_detail) {_line=constrain(_line+delta,0,255);return;}
  int n=ui.notifications.count();_sel=constrain(_sel+delta,0,n?n-1:0);
  const auto* e=ui.notifications.at(_sel);_selected=e?e->sequence:0;
}
void NotificationsScreen::draw() {
  auto& c=ui.cv();c.fillScreen(C_BG);ui.drawStatusBar("Notifications");c.setTextSize(1);ui.contentFont();
  if(_confirm) {
    c.setTextColor(C_FG);c.setCursor(15,65);c.print("Clear all notification history?");
    c.setCursor(15,85);c.print("Chats and contacts will be kept.");
    button(c,35,130,110,"Cancel");button(c,175,130,110,"Clear all");
    c.setTextColor(C_FG_DIM);c.setCursor(15,180);c.print("Y: clear   N / Back: cancel");return;
  }
  if(_detail) {
    char when[48];date(when,sizeof(when),_snapshot);
    c.setTextColor(C_FG_DIM);c.setCursor(8,30);c.print(when);
    c.setTextColor(C_CYAN);
    for(unsigned i=0;i<strlen(_snapshot.title);i+=48) {char t[49];snprintf(t,sizeof(t),"%.48s",_snapshot.title+i);c.setCursor(8,46+(i/48)*12);c.print(t);}
    // Fixed-width wrapping with explicit newline support; no canvas auto-wrap.
    unsigned n=0,col=0;
    for(const char* p=_snapshot.text;*p;p++) {
      if(*p=='\n'){++n;col=0;continue;}
      if(col==48){++n;col=0;}++col;
    }
    int total=n+1;_line=constrain(_line,0,total>10?total-10:0);
    c.setTextColor(C_FG);n=col=0;
    for(const char* p=_snapshot.text;*p;p++) {
      if(*p=='\n'){++n;col=0;continue;}
      if(col==48){++n;col=0;}
      if(n>=(unsigned)_line && n<(unsigned)(_line+10)) {
        c.setCursor(8+col*6,78+(n-_line)*12);c.write(*p);
      }
      ++col;
    }
    button(c,8,216,75,"List");button(c,147,216,75,"Up");button(c,235,216,75,"Down");return;
  }
  int count=ui.notifications.count();
  if(_selected) for(int i=0;i<count;i++) if(ui.notifications.at(i)->sequence==_selected){_sel=i;break;}
  _sel=constrain(_sel,0,count?count-1:0);
  if(_sel<_top)_top=_sel;if(_sel>=_top+4)_top=_sel-3;
  c.setTextColor(C_FG_DIM);c.setCursor(8,32);c.printf("%d / 100 saved alerts",count);
  button(c,243,25,68,"Clear");
  ui.contentFont();
  if(!count) {c.setCursor(16,95);c.print(ui.notifications.ready()?"No notifications yet.":"Notification memory unavailable.");c.setCursor(16,113);c.print("New messages and discoveries appear here.");}
  for(int row=0;row<4 && _top+row<count;row++) {
    int index=_top+row,y=52+row*37;const auto* e=ui.notifications.at(index);
    c.fillRoundRect(4,y,312,35,3,index==_sel?C_ACCENT_DK:C_BG_ALT);
    c.setTextColor(0xffff);c.setCursor(9,y+3);c.printf("%.49s",e->title);
    char when[48];date(when,sizeof(when),*e);c.setTextColor(C_FG_DIM);c.setCursor(9,y+14);c.print(when);
    char preview[50];snprintf(preview,sizeof(preview),"%.49s",e->text);for(char* p=preview;*p;p++)if(*p=='\n')*p=' ';
    c.setCursor(9,y+25);c.print(preview);
  }
  c.setTextColor(ui.notifications.saveFailed()?C_RED:C_FG_DIM);c.setCursor(8,203);
  c.print(ui.notifications.saveFailed()?"Save pending: flash write failed":"Tap item / Enter: view   C: clear");
  button(c,8,216,85,"Up");button(c,118,216,85,"View");button(c,228,216,85,"Down");
}
bool NotificationsScreen::nav(NavEvent e) {
  if(e==NAV_BACK) {if(_confirm){_confirm=false;return true;}if(_detail){_detail=false;return true;}return false;}
  if(e==NAV_UP || e==NAV_DOWN){move(e==NAV_UP?-1:1);return true;}
  if(e==NAV_SELECT){if(!_confirm && !_detail)open();return true;}
  return false;
}
bool NotificationsScreen::key(uint8_t k) {
  if(_confirm){if(k=='y'||k=='Y'){clear();return true;}if(k=='n'||k=='N'||k==27){_confirm=false;return true;}return false;}
  if(k==27)return nav(NAV_BACK);
  if(k=='c'||k=='C'){if(!_detail && ui.notifications.count())_confirm=true;return true;}
  if(k==13)return nav(NAV_SELECT);
  return false;
}
bool NotificationsScreen::touch(const TouchEvent& e) {
  if(e.kind==TouchEvent::DRAG){_drag+=e.dy;if(_drag>=18){move(-1);_drag=0;}if(_drag<=-18){move(1);_drag=0;}return true;}
  if(e.kind!=TouchEvent::TAP)return false;
  if(_confirm){if(e.y>=130&&e.y<150){if(e.x>=35&&e.x<145)_confirm=false;else if(e.x>=175&&e.x<285)clear();}return true;}
  if(e.y>=216){if(e.x<95){if(_detail)_detail=false;else move(-1);}else if(e.x>=228)move(1);else if(_detail)move(-1);else open();return true;}
  if(_detail)return false;
  if(e.y>=25&&e.y<45&&e.x>=243){if(ui.notifications.count())_confirm=true;return true;}
  if(e.y>=52&&e.y<200){int i=_top+(e.y-52)/37;if(i<(int)ui.notifications.count()){_sel=i;open();}return true;}
  return false;
}
