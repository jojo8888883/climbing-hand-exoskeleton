#include <iostream>
#include "../firmware/climb/climb.ino"

static void assert_command(std::size_t offset, const std::array<int,5>& ticks){
    for(std::size_t i=0; i<5; ++i){
        const auto& event=bench::motor.at(offset+i);
        assert(event.id==int(i)+1 && event.position==ticks[i]);
    }
}

int main(int argc, char** argv){
    using namespace bench;
    const std::array<int,5> opened{140,1023,1023,1023,1023};
    const std::array<int,5> closed{70,390,434,410,450};
    if(argc!=2) return 2;
    std::string scenario=argv[1];
    setup();
    assert_command(0,opened);
    loop();
    assert(motor.size()==5 && light.size()==1 && light[0].position==LOW);
    if(scenario=="idle") return 0;
    button=LOW;
    right=left=300;
    next_left=210;
    next_right=270;
    if(scenario=="right-edge") right=250;
    else if(scenario=="left-edge") left=250;
    else if(scenario=="left-drop"){next_right=0;next_left=49;}
    else if(scenario=="timeout"){next_right=250;next_left=50;}
    else if(scenario!="regrip" && scenario!="stop") return 2;
    loop();
    assert_command(5,closed);
    if(scenario=="right-edge" || scenario=="left-edge"){
        assert(motor.size()==10 && light.size()==1);
        return 0;
    }
    assert_command(10,opened);
    assert(motor[10].at==motor[5].at+1000+2000);
    if(scenario=="timeout"){
        assert(motor.size()==15 && light.size()==1);
        assert(now-motor[10].at==19200);
        // The sketch starts a new cycle when loop() is called again.
        right=left=0;
        button=HIGH;
        loop();
        assert_command(15,closed);
        return 0;
    }
    assert_command(15,closed);
    assert(motor.size()==20 && light.size()==3);
    assert(light[1].position==HIGH && light[2].position==LOW);
    assert(light[1].at==motor[15].at && light[2].at-light[1].at==4000);
    if(scenario=="stop"){
        right=left=0;
        button=HIGH;
        loop();
        button=LOW;
        loop();
        assert(!isRunning);
        assert_command(motor.size()-5,opened);
    }
    for(std::size_t i=0;i<motor.size();i+=5)
        std::cout<<motor[i].at<<" ms  "<<(motor[i].position==140?"OPEN":"CLOSE")<<"\n";
}
