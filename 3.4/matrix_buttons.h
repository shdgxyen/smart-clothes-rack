#ifndef _Matrix_buttons_H_
#define _Matrix_buttons_H_



class Matrix_buttons
{
    public:
        Matrix_buttons();
        String get_follow_sensor(uint8_t id);
  //void run(int speed1,int speed2);
};

Matrix_buttons::Matrix_buttons() 
{
 
}
String Matrix_buttons::get_follow_sensor(uint8_t id){
 
  uint16_t button=0;
  String key = "";
  button = analogRead(id);
  if (((button>10) && (button<40))) {
    key = "1";
  }
  else if (((button>230) && (button<260))) {
    key = "2";
  }
  else if (((button>470) && (button<500))) {
    key = "3";
  }
  else if (((button>70) && (button<100))) {
    key = "4";
  }
  else if (((button>280) && (button<310))) {
    key = "5";
  }
  else if (((button>530) && (button<560))) {
    key = "6";
  }
  else if (((button>110) && (button<140))) {
    key = "7";
  }
  else if (((button>350) && (button<380))) {
    key = "8";
  }
  else if (((button>600) && (button<630))) {
    key = "9";
  }
  else if (((button>400) && (button<430))) {
    key = "0";
  }
  else if (((button>180) && (button<210))) {
    key = "*";
  }
  else if (((button>640) && (button<660))) {
    key = "#";
  }
  else if (((button>680) && (button<710))) {
    key = "A";
  }
  else if (((button>730) && (button<760))) {
    key = "B";
  }
  else if (((button>790) && (button<820))) {
    key = "C";
  }
  else if (((button>860) && (button<890))) {
    key = "D";
  }
  else {
    key = "NULL";
  }

  
  delay(5);
 
  return key;
  
  
  
}

#endif
