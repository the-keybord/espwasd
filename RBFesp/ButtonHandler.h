#pragma once
#include "RemoteCore.h"

void userSetup() {
  pinMode(23,OUTPUT);
}

void onButton(KeyEvent event) {
  if (event.key == 'W')
  {
    if(event.pressed)
    {
      tone(23,262);
    }
    else
    {
      noTone(23);
    }
  }
  if (event.key == 'S')
  {
    if(event.pressed)
    {
      tone(23,320);
    }
    else
    {
      noTone(23);
    }
  }
  if (event.key == 'A')
  {
    if(event.pressed)
    {
      tone(23,650);
    }
    else
    {
      noTone(23);
    }
  }
  if (event.key == 'D')
  {
    if(event.pressed)
    {
      tone(23,1500);
    }
    else
    {
      noTone(23);
    }
  }
}
