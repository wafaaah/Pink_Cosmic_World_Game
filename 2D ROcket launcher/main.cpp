#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

const int W=1000,H=700;
const float PI=3.14159f;

int scene=0,lives=3,score=0,hearts=0,ufos=0,aliens=0,lasers=0;
float t=0,rx=120,ry=350;
bool gameOver=false,landed=false,showFailDash=false;

struct Obj{float x,y,v,p;bool on;};
vector<Obj> HRT,UFO,ALI,LSR;

void nextScene();

/* ---------- BASIC ---------- */
float D(float a,float b,float c,float d){
    return sqrt((a-c)*(a-c)+(b-d)*(b-d));
}

float C(float v,float a,float b){
    return max(a,min(v,b));
}

void txt(float x,float y,string s){
    glColor3f(1,.8f,.95f);
    glRasterPos2f(x,y);
    for(char c:s)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,c);
}

void box(float x,float y,float a,float b){
    glBegin(GL_QUADS);
    glVertex2f(x,y);glVertex2f(a,y);
    glVertex2f(a,b);glVertex2f(x,b);
    glEnd();
}

void cir(float x,float y,float r){
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x,y);
    for(int i=0;i<=30;i++){
        float a=2*PI*i/30;
        glVertex2f(x+cos(a)*r,y+sin(a)*r);
    }
    glEnd();
}

/* ---------- BACKGROUND ---------- */
void bg(){
    glBegin(GL_QUADS);
    glColor3f(.08,.02,.18);
    glVertex2f(0,0);glVertex2f(W,0);
    glColor3f(.55,.12,.48);
    glVertex2f(W,H);glVertex2f(0,H);
    glEnd();

    for(int i=0;i<70;i++){
        glColor3f(1,.8f,.95f);
        cir((i*137)%W,150+(i*71)%500,1.5f);
    }
}

/* ---------- ROCKET ---------- */
void rocket(){
    glColor3f(1,.9f,.96f);
    box(rx-22,ry-35,rx+22,ry+30);

    glColor3f(1,.4f,.7f);
    glBegin(GL_TRIANGLES);
    glVertex2f(rx-22,ry+30);
    glVertex2f(rx+22,ry+30);
    glVertex2f(rx,ry+65);
    glEnd();

    glColor3f(.35,.2,.5);
    cir(rx,ry+12,12);

    glColor3f(1,.55f,.15f);
    glBegin(GL_TRIANGLES);
    glVertex2f(rx-13,ry-35);
    glVertex2f(rx+13,ry-35);
    glVertex2f(rx,ry-75);
    glEnd();
}

/* ---------- HEART ---------- */
void heart(float x,float y){
    glColor3f(1,.25f,.65f);
    cir(x-8,y+5,10);
    cir(x+8,y+5,10);

    glBegin(GL_TRIANGLES);
    glVertex2f(x-18,y+7);
    glVertex2f(x+18,y+7);
    glVertex2f(x,y-20);
    glEnd();
}

/* ---------- UFO ---------- */
void ufo(float x,float y){
    glColor3f(.65,.35f,.85f);
    cir(x,y+5,14);

    glColor3f(1,.45f,.75f);
    box(x-28,y-5,x+28,y+6);

    glColor3f(.75f,1,.9f);
    cir(x-14,y-8,3);
    cir(x,y-8,3);
    cir(x+14,y-8,3);
}

/* ---------- INIT ---------- */
void init(){
    HRT.clear();
    UFO.clear();
    ALI.clear();
    LSR.clear();

    float p[5][2]={
        {180,350},{350,450},{520,300},
        {680,430},{850,340}
    };

    for(int i=0;i<5;i++)
        HRT.push_back({
            p[i][0],p[i][1],0,float(i),true
        });

    for(int i=0;i<7;i++)
        UFO.push_back({
            float(150+rand()%700),
            float(250+rand()%260),
            0,float(i),true
        });

    for(int i=0;i<5;i++)
        ALI.push_back({
            float(650+i*60),
            float(280+i*50),
            -40.0f-i*8.0f,
            float(i),true
        });
}

/* ---------- GAME TIME ---------- */
int limit(){
    if(scene==0)return 15;
    if(scene==5)return 15;
    if(scene==6)return 20;
    if(scene==8)return 10;
    return 0;
}

/* ---------- HUD ---------- */
void hud(string title,string hint){
    glColor4f(.12,.03,.18,.9);
    box(20,570,980,680);

    txt(40,640,title);
    txt(40,605,"SCORE: "+to_string(score));
    txt(190,605,"LIVES: "+to_string(lives));
    txt(330,605,"HEARTS: "+to_string(hearts));
    txt(480,605,"UFOs: "+to_string(ufos));
    txt(620,605,"ALIENS: "+to_string(aliens));

    if(limit()>0)
        txt(800,605,
            "TIME: "+to_string(max(0,limit()-(int)t)));

    txt(40,45,hint);
}

/* ---------- VILLAGE ---------- */
void village(){
    bg();

    glColor3f(.35,.12,.3);
    box(0,170,1000,250);

    glColor3f(.7,.35,.6);
    box(80,250,210,380);
    box(760,250,900,380);

    glColor3f(1,.4f,.7f);
    glBegin(GL_TRIANGLES);
    glVertex2f(60,380);
    glVertex2f(145,450);
    glVertex2f(230,380);
    glVertex2f(735,380);
    glVertex2f(830,455);
    glVertex2f(925,380);
    glEnd();

    for(auto &h:HRT)
        if(h.on)
            heart(h.x,h.y+sin(t*2+h.p)*8);

    rocket();

    hud("FAIRY VILLAGE",
        "A/D or ARROWS: Move | Collect 5 Hearts");
}

/* ---------- LAUNCHPAD ---------- */
void launch(){
    bg();

    glColor3f(.3,.15,.35);
    box(300,150,700,190);

    rocket();

    txt(350,500,"DREAM LAUNCH PAD");

    hud("LAUNCHPAD",
        "ENTER: Continue to Countdown");
}

/* ---------- COUNTDOWN ---------- */
void countdown(){
    bg();

    float p=.5f+.5f*sin(t*5);

    glColor4f(1,.25f,.70f,.10f+.10f*p);
    cir(500,390,150+30*p);

    rocket();

    int n=3-(int)t;

    if(n>0){
        txt(475,450,to_string(n));
        txt(380,350,"MAGICAL COUNTDOWN");
    }
    else{
        txt(455,450,"GO!");
        txt(355,350,"MAGICAL COUNTDOWN");
    }

    hud("COUNTDOWN",
        "Watch the magic: 3  2  1  GO!");
}

/* ---------- LIFTOFF ---------- */
void liftoff(){
    bg();

    float old=ry;
    ry=180+t*55;
    rocket();
    ry=old;

    glColor4f(1,.35f,.75f,.25f+.15f*sin(t*8));
    cir(500,180,80+20*sin(t*6));

    txt(410,520,"LIFT-OFF!");

    hud("MAGICAL LIFT-OFF",
        "Rocket rising into the pink atmosphere...");

    if(t>=3.0f)
        nextScene();
}

/* ---------- ATMOSPHERE ---------- */
void atmosphere(){
    bg();

    float ox=rx,oy=ry;

    rx=500+sin(t)*100;
    ry=350+sin(t*2)*70;

    rocket();

    rx=ox;
    ry=oy;

    float q;

    if(t<2.0f)
        q=t/2.0f;
    else if(t<4.0f)
        q=1.0f;
    else
        q=(6.0f-t)/2.0f;

    q=C(q,0,1);

    glColor4f(1,.18f,.65f,.28f*q);
    box(0,0,W,H);

    glColor4f(1,.65f,.90f,.18f*q);
    cir(500,350,260+80*sin(t*2));

    txt(350,520,"PINK ATMOSPHERE");

    hud("ATMOSPHERE",
        "Entering the pink cosmic dream...");

    if(t>=6.0f)
        nextScene();
}

/* ---------- UFO HUNT ---------- */
void ufoHunt(){
    bg();

    for(auto &u:UFO)
        if(u.on)
            ufo(u.x,u.y+sin(t*2+u.p)*7);

    for(int i=0;i<4;i++){
        float x=fmod(150+i*230+t*60,900);

        glColor3f(.45,.2,.55);
        cir(x,250+i*65,18);
    }

    rocket();

    hud("COSMIC UFO HUNT",
        "A/D/W/S: Move | Collect 7 UFOs");
}

/* ---------- ALIEN ---------- */
void alien(float x,float y){
    glColor3f(.7,.35,.8);
    cir(x,y,25);

    glColor3f(.2,.05,.25);
    cir(x-8,y+5,5);
    cir(x+8,y+5,5);

    glColor3f(.9,.5f,.9f);
    glBegin(GL_LINES);
    glVertex2f(x-10,y+25);
    glVertex2f(x-18,y+42);
    glVertex2f(x+10,y+25);
    glVertex2f(x+18,y+42);
    glEnd();
}

/* ---------- BATTLE ---------- */
void battle(){
    bg();

    for(auto &a:ALI)
        if(a.on)
            alien(a.x,a.y+sin(t*2+a.p)*25);

    rocket();

    for(auto &l:LSR)
        if(l.on){
            glColor3f(1,.5f,.9f);
            box(l.x,l.y-4,l.x+30,l.y+4);
        }

    hud("UFO / ALIEN BATTLE",
        "A/D/W/S: Move | SPACE: Fire | Destroy 5");
}

/* ---------- MOON ---------- */
void moon(float x,float y,float r){
    glColor3f(.8,.72,.9);
    cir(x,y,r);

    glColor3f(.62,.55,.7);
    cir(x-r*.3f,y+r*.2f,r*.13f);
    cir(x+r*.25f,y-r*.2f,r*.17f);
}

/* ---------- APPROACH ---------- */
void approach(){
    bg();

    moon(650,390,150);

    glColor3f(.2,.5,.9);
    cir(150,470,55);

    rocket();

    txt(390,530,"MOON APPROACH");

    hud("MOON APPROACH",
        "ENTER: Continue to Landing");
}

/* ---------- LANDING ---------- */
void landing(){
    bg();

    moon(500,500,120);

    glColor3f(.3,.25,.4);
    box(0,0,1000,170);

    glColor3f(1,.5f,.8f);
    box(430,170,570,190);

    rocket();

    txt(390,350,"ALIGN WITH THE MOON PAD");

    hud("MOON LANDING",
        "LEFT/RIGHT: Align | ENTER: Land");
}

/* ---------- FINALE ---------- */
void finale(){
    bg();

    moon(500,390,130);
    rocket();

    txt(340,560,"MISSION COMPLETE!");
    txt(370,510,"THE COSMIC DREAM IS SAFE");
    txt(420,460,"SCORE: "+to_string(score));

    hud("COSMIC DREAM COMPLETE",
        "ENTER: Open Dashboard");
}

/* ---------- DASHBOARD ---------- */
void dashboard(){
    bg();

    glColor4f(.12,.03,.18,.95);
    box(100,120,900,570);

    txt(300,520,"COSMIC MISSION DASHBOARD");
    txt(400,485,"PINK COSMIC DREAM");

    txt(200,420,"FINAL SCORE: "+to_string(score));
    txt(200,380,"LIVES: "+to_string(lives));
    txt(200,340,"HEARTS: "+to_string(hearts));
    txt(200,300,"UFOs COLLECTED: "+to_string(ufos));
    txt(200,260,"ALIENS DESTROYED: "+to_string(aliens));
    txt(200,220,"LASERS FIRED: "+to_string(lasers));

    string rank;

    if(score>=800)
        rank="COSMIC FAIRY";
    else if(score>=500)
        rank="COSMIC EXPLORER";
    else if(score>=300)
        rank="DREAM PILOT";
    else
        rank="SPACE ROOKIE";

    txt(200,170,"MISSION RANK: "+rank);

    txt(40,45,"N: Next | B: Previous | R: Restart");
}

/* ---------- LIFE ---------- */
void loseLife(){
    lives--;

    if(lives<=0){
        lives=0;
        gameOver=true;
    }
}

/* ---------- RESET GAME ---------- */
void resetGame(){
    scene=0;
    lives=3;
    score=0;
    hearts=0;
    ufos=0;
    aliens=0;
    lasers=0;

    gameOver=false;
    landed=false;
    showFailDash=false;

    rx=120;
    ry=350;
    t=0;

    init();
}

/* ---------- NEXT SCENE ---------- */
void nextScene(){
    scene++;
    t=0;

    if(scene==5){
        rx=150;
        ry=350;

        for(auto &u:UFO)
            u.on=true;
    }

    if(scene==6){
        rx=150;
        ry=350;

        ALI.clear();

        for(int i=0;i<5;i++)
            ALI.push_back({
                float(650+i*60),
                float(280+i*50),
                -40.0f-i*8.0f,
                float(i),
                true
            });
    }

    if(scene==8){
        rx=500;
        ry=430;
        landed=false;
    }
}

/* ---------- UPDATE ---------- */
void update(int){

    if(!gameOver){

        /* animation and gameplay timers */
        if(scene==0 || scene==2 || scene==3 ||
           scene==4 || scene==5 || scene==6 ||
           scene==7 || scene==8 || scene==9)
            t+=.016f;

        /* MAGICAL COUNTDOWN */
        if(scene==2 && t>=4.0f)
            nextScene();

        /* HEART GAME */
        if(scene==0){

            for(auto &h:HRT)
                if(h.on && D(rx,ry,h.x,h.y)<45){
                    h.on=false;
                    hearts++;
                    score+=50;
                }

            if(hearts==5){
                score+=100;
                nextScene();
            }

            if(scene==0 && t>15){
                loseLife();

                if(!gameOver){
                    t=0;
                    rx=120;
                    ry=350;

                    for(auto &h:HRT)
                        h.on=true;
                }
            }
        }

        /* UFO GAME */
        if(scene==5){

            for(auto &u:UFO)
                if(u.on && D(rx,ry,u.x,u.y)<45){
                    u.on=false;
                    ufos++;
                    score+=40;
                }

            if(ufos==7){
                score+=100;
                nextScene();
            }

            if(scene==5 && t>15){
                loseLife();

                if(!gameOver){
                    t=0;
                    rx=150;
                    ry=350;

                    for(auto &u:UFO)
                        u.on=true;
                }
            }
        }

        /* BATTLE */
        if(scene==6){

            for(auto &a:ALI)
                if(a.on){
                    a.x+=a.v*.016f;

                    if(a.x<550)
                        a.x=950;
                }

            for(auto &l:LSR)
                if(l.on)
                    l.x+=l.v*.016f;

            for(auto &l:LSR)
                if(l.on)
                    for(auto &a:ALI)
                        if(a.on && D(l.x,l.y,a.x,a.y)<35){

                            a.on=false;
                            l.on=false;
                            aliens++;
                            score+=150;
                        }

            if(aliens>=5)
                nextScene();

            if(scene==6 && t>20){

                loseLife();

                if(!gameOver){
                    t=0;
                    aliens=0;

                    for(auto &a:ALI)
                        a.on=true;

                    LSR.clear();
                }
            }
        }

        /* LANDING */
        if(scene==8){

            ry-=.7f;

            if(ry<210)
                ry=210;

            if(t>10){

                loseLife();

                if(!gameOver){
                    t=0;
                    rx=500;
                    ry=430;
                }
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16,update,0);
}

/* ---------- KEYBOARD ---------- */
void key(unsigned char k,int,int){

    if(k=='r'||k=='R'){
        resetGame();
        return;
    }

    /* Dashboard after mission failure */
    if(gameOver){
        if(k=='d'||k=='D')
            showFailDash=true;
        return;
    }

    /* manual next */
    if(k==13){

        if(scene==0 && hearts>=3)
            nextScene();

        else if(scene==1)
            nextScene();

        else if(scene==2 && t>=3.0f)
            nextScene();

        else if(scene==3)
            nextScene();

        else if(scene==4)
            nextScene();

        else if(scene==5 && ufos>=4)
            nextScene();

        else if(scene==7)
            nextScene();

        else if(scene==8){

            if(rx>=440 && rx<=560 && ry<=250){
                landed=true;
                score+=250;
                nextScene();
            }
            else
                loseLife();
        }

        else if(scene==9)
            nextScene();

        return;
    }

    /* manual next for presentation */
    if(k=='n'||k=='N'){
        if(scene<10)
            nextScene();
        return;
    }

    /* previous */
    if(k=='b'||k=='B'){
        if(scene>0){
            scene--;
            t=0;
        }
        return;
    }

    /* movement */
    if(k=='a'||k=='A')
        rx-=25;

    if(k=='d'||k=='D')
        rx+=25;

    if(k=='w'||k=='W')
        ry+=25;

    if(k=='s'||k=='S')
        ry-=25;

    rx=C(rx,70,930);
    ry=C(ry,210,530);

    /* laser */
    if(k==' ' && scene==6){

        LSR.push_back({
            rx+25,ry,650,0,true
        });

        lasers++;
    }
}

/* ---------- SPECIAL KEYS ---------- */
void special(int k,int,int){

    if(k==GLUT_KEY_LEFT)
        rx-=25;

    if(k==GLUT_KEY_RIGHT)
        rx+=25;

    if(k==GLUT_KEY_UP)
        ry+=25;

    if(k==GLUT_KEY_DOWN)
        ry-=25;

    rx=C(rx,70,930);
    ry=C(ry,210,530);

    glutPostRedisplay();
}

/* ---------- DRAW ---------- */
void draw(){

    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if(gameOver && !showFailDash){

        bg();

        txt(390,430,"MISSION FAILED");
        txt(370,380,"SCORE: "+to_string(score));
        txt(330,320,"D: OPEN DASHBOARD");
        txt(360,280,"R: RESTART MISSION");
    }

    else if(gameOver && showFailDash){

        dashboard();

        txt(355,115,"MISSION FAILED - RESULTS SAVED");
    }

    else{

        switch(scene){

            case 0:
                village();
                break;

            case 1:
                launch();
                break;

            case 2:
                countdown();
                break;

            case 3:
                liftoff();
                break;

            case 4:
                atmosphere();
                break;

            case 5:
                ufoHunt();
                break;

            case 6:
                battle();
                break;

            case 7:
                approach();
                break;

            case 8:
                landing();
                break;

            case 9:
                finale();
                break;

            case 10:
                dashboard();
                break;
        }
    }

    glutSwapBuffers();
}

/* ---------- RESHAPE ---------- */
void reshape(int w,int h){

    glViewport(0,0,w,h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0,W,0,H);

    glMatrixMode(GL_MODELVIEW);
}

/* ---------- MAIN ---------- */
int main(int argc,char**argv){

    srand(time(0));

    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA);
    glutInitWindowSize(W,H);

    glutCreateWindow(
        "Pink Cosmic Dream - 2D Rocket Mission"
    );

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    init();

    glutDisplayFunc(draw);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(key);
    glutSpecialFunc(special);

    glutTimerFunc(16,update,0);

    glutMainLoop();

    return 0;
}
