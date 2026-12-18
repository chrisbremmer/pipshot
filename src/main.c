#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

/* Pipshot. The pocket orchards. Coordinates in the physics loop are quarter pixels. */
typedef uint8_t u8;
typedef int8_t i8;
typedef int16_t i16;
typedef uint16_t u16;
#define NIGHT RGB(3,4,9)
#define CREAM RGB(31,31,25)
#define CITRON RGB(31,26,7)
#define MINT RGB(11,30,20)
#define BERRY RGB(31,7,11)
#define INK RGB(1,1,5)
#define SKY RGB(6,21,31)
#define PLUM RGB(24,12,31)

static const u16 garden[] = {
    NIGHT, RGB(4,6,12), RGB(6,9,15), RGB(10,14,19),
    NIGHT, RGB(4,10,14), RGB(5,18,16), MINT,
    NIGHT, RGB(15,3,11), BERRY, CREAM,
    NIGHT, RGB(24,9,6), CITRON, CREAM,
    NIGHT, RGB(11,6,20), PLUM, CREAM,
    NIGHT, RGB(4,11,16), RGB(6,20,22), MINT,
    NIGHT, RGB(8,8,14), RGB(31,18,12), CREAM,
    NIGHT, RGB(12,3,11), BERRY, CITRON
};
static const u16 autumn[] = {
    NIGHT, RGB(6,5,12), RGB(8,7,14), RGB(13,12,20),
    NIGHT, RGB(10,5,15), RGB(18,8,20), RGB(31,17,19)
};
static const u16 objects[] = {
    NIGHT, INK, CITRON, CREAM,
    NIGHT, RGB(4,12,14), MINT, CREAM,
    NIGHT, RGB(9,5,14), BERRY, CREAM,
    NIGHT, RGB(3,13,24), SKY, CREAM,
    NIGHT, RGB(13,6,18), PLUM, CREAM,
    NIGHT, RGB(18,7,6), RGB(31,16,5), CITRON
};

/* Hand-cut 5x7. Reserve one row of breathing room between lines. */
static const u8 letters[][7] = {
    {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{15,16,16,16,16,16,15},
    {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
    {15,16,16,19,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
    {7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},{17,25,21,21,19,17,17},{14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14},{1,1,2,4,8,16,16},{4,4,4,4,4,0,4},
    {0,0,4,14,4,0,0},{0,0,0,14,0,0,0},{0,8,4,2,4,8,0},{0,2,4,8,4,2,0},
    {0,0,0,0,0,0,0},{4,4,14,31,14,4,4},{0,0,0,0,0,0,4}
};
#define BLANK 42
#define DUST 45
#define VINE 49
#define LEAF 50
#define STEM 51
#define PETAL 52
#define SOIL 53
#define APPLE 54
#define STAR 58
#define GRAPE 62
#define BEE 66
#define WING 70
#define CAP 74
#define BURST 78
#define LOGO 80
/* Pixels 1, 2, 3 are shade, body, glint. */
static const char details[][65] = {
  "........" "........" "........" "...1...." "........" "........" "........" "........",
  "........" "........" "...1...." "..121..." "...1...." "........" "........" "........",
  "........" ".1......" "..1.1..." "...1...." "........" "........" "........" "........",
  "........" ".....2.." "........" "...1...." "........" "......1." "........" "........",
  "11111111" "22222222" "13223112" ".132121." "..11131." "....11.." "........" "........",
  "11111111" "12322222" "12232111" ".122321." "..12231." "...1221." "....111." "........",
  "11221..." "12321..." "1231...." "1221.111" "11211221" ".122231." ".12311.." ".1221...",
  "11122111" "11232211" ".123321." "22333322" "32233223" "11133111" ".11221.." "...11...",
  "....11.." "..11231." "11122111" "12222222" "23323233" "11111111" "........" "........"
};
static const char apple[] =
 "..........2222.."
 "......33.2221..."
 ".......32211...."
 "....222122222..."
 "...23322222221.."
 "..2332222222221."
 "..2322222222221."
 "..2222222222221."
 "..2222222222221."
 "..2222222222211."
 "..2222222222211."
 "...22222222211.."
 "....222222211..."
 ".....1121111...."
 "................"
 "................";
static const char star[] =
 ".......22......."
 "......2332......"
 "......2321......"
 ".....233221....."
 "2222223322222222"
 "2333322222222221"
 ".12322222222221."
 "..122222222221.."
 "...1222222221..."
 "...2222222221..."
 "...2222112221..."
 "..22221..12221.."
 "..2211....1221.."
 "..11........11.."
 "................"
 "................";
static const char grape[] =
 "....2221.22....."
 "....122212......"
 ".....1122......."
 "...2222112222..."
 "..233222123322.."
 "..232222123222.."
 "..222221122221.."
 "...2211222211..."
 "....11233221...."
 ".....1222211...."
 "......11111....."
 "......2322......"
 "......2221......"
 ".......11......."
 "................"
 "................";
static const char beetle[] =
 "...33......33..."
 "....1......1...."
 ".....111111....."
 "....11111111...."
 "...1133113311..."
 ".11113311331111."
 "...1111111111..."
 "..122331133221.."
 ".12233211223321."
 ".12222211222221."
 ".12112211221121."
 ".12112211221121."
 "..122221122221.."
 ".11122111122111."
 "...1111111111..."
 ".....1....1.....";
static const char flying[] =
 "..33........33.."
 "...11......11..."
 ".....111111....."
 "....11111111...."
 "...1133113311..."
 "..111331133111.."
 ".22111111111122."
 "1233221111223321"
 "1232222112222321"
 "1221122112211221"
 "1221122112211221"
 ".12222133122221."
 "..122133331221.."
 "...1111331111..."
 ".....111111....."
 "....11....11....";
static const char mushroom[] =
 "................"
 "......2222......"
 "....22333322...."
 "...2223333222..."
 "..233223322332.."
 ".23332222223332."
 ".23322222222332."
 "1222222222222221"
 "1111111111111111"
 "...1113333111..."
 ".....313313....."
 ".....313313....."
 ".....333333....."
 "......1111......"
 "................"
 "................";
static const char ping[] =
 "...2...." "...3...." "..232..." "2333332." "..232..." "...3...." "...2...." "........"
 "........" "........" "...2...." "..232..." "...2...." "........" "........" "........";

static u8 glyph(char c) {
    if (c >= 'A') return c - 'A';
    if (c >= '0' && c <= '9') return c - '0' + 26;
    switch (c) {
        case '/':return 36; case '!':return 37; case '+':return 38; case '-':return 39;
        case '>':return 40; case '<':return 41; case '*':return 43; case '.':return 44;
    }
    return BLANK;
}
static u8 tile[16];
static void art(u8 n, const char *pixels, u8 stride) {
    u8 i,j,a,b,c;
    for(i=0;i<8;i++) {
        a=b=0;
        for(j=0;j<8;j++) {
            c=pixels[j];
            a<<=1; b<<=1;
            if(c=='1'||c=='3') a++;
            if(c=='2'||c=='3') b++;
        }
        tile[2*i]=a; tile[2*i+1]=b;
        pixels+=stride;
    }
    set_bkg_data(n,1,tile);
    if(n>=BEE) set_sprite_data(n,1,tile);
}
static void medium(u8 n,const char *p) {
    art(n,p,16); art(n+1,p+8,16); art(n+2,p+128,16); art(n+3,p+136,16);
}
static u8 sign[18*4*16];
static void paint(u8 x,u8 y,u8 color) {
    u16 k=((u16)(y>>3)*18+(x>>3))*16+2*(y&7);
    u8 bit=128>>(x&7);
    if(color&1)sign[k]|=bit; else sign[k]&=~bit;
    if(color&2)sign[k+1]|=bit; else sign[k+1]&=~bit;
}
static void lettering(void) {
    const char *s="PIPSHOT";
    u8 i,x,y,r,h,j,c,a,b,v;
    for(h=0;h<2;h++) for(i=0;i<7;i++){
        c=glyph(s[i]);
        for(r=0;r<7;r++) {
            v=letters[c][r];
            for(j=0;j<5;j++) if(v&(16>>j)) {
                x=3+i*20+j*3+((u8)(6-r)>>1);
                y=1+(i&1)*2+r*3;
                for(a=0;a<5;a++) for(b=0;b<4;b++) {
                    paint(x+a,y+b+(h?0:4),h?(r<4?3:2):1);
                }
            }
        }
    }
    set_bkg_data(LOGO,72,sign);
}
static void setup(void) {
    u8 i,r,a;
    for(i=0;i<DUST;i++) {
        for(r=0;r<7;r++) {
            a=letters[i][r]<<2;
            tile[r*2]=a; tile[r*2+1]=a;
        }
        tile[14]=tile[15]=0;
        set_bkg_data(i,1,tile);
    }
    for(i=0;i<9;i++)art(i+DUST,details[i],8);
    medium(APPLE,apple); medium(STAR,star); medium(GRAPE,grape);
    medium(BEE,beetle); medium(WING,flying); medium(CAP,mushroom);
    art(BURST,ping,8); art(BURST+1,ping+64,8);
    lettering();
    set_bkg_palette(0,8,garden);
    set_sprite_palette(0,6,objects);
}

/* A bouncing bass figure and a syncopated reed tune leave pulse 1 for the beetle. */
static const u16 scale[] = {0,1547,1602,1650,1714,1750,1798,1825,1849,1881,1899,1923,1937,1949};
static const u8 tune[] = {
    3,0,5,6,0,8,7,0,6,0,3,0,2,0,1,0, 2,0,4,5,0,7,0,6,5,0,4,0,0,1,2,0,
    3,0,5,6,0,8,0,10,9,0,8,0,6,0,5,0, 4,0,2,0,5,0,4,5,6,0,0,0,0,5,0,0
};
static const u16 roots[]={1547,1714,1626,1798,1602,1750,1714,1452,1547,1714,1626,1798,1602,1714,1547,1452};
static u8 tick,beat,clock8,muted;
static void voice(u16 f,u8 envelope,u8 bend) {
    if(muted)return;
    NR10_REG=bend; NR11_REG=0x80; NR12_REG=envelope;
    NR13_REG=f; NR14_REG=0x80|(f>>8);
}
static void tap(u8 level,u8 pitch) {
    if(muted)return;
    NR41_REG=0; NR42_REG=level; NR43_REG=pitch; NR44_REG=0x80;
}
static void audio(void) {
    u8 i,n;
    u16 f;
    if(muted || ++tick<9)return;
    tick=0;
    i=beat;
    if(!(i&3)){
        f=roots[i>>2]; NR32_REG=0x60; NR33_REG=f; NR34_REG=0x80|(f>>8);
    } else if((i&3)==3) NR32_REG=0;
    n=tune[i];
    if(n) {
        f=scale[n]; NR21_REG=i&16?0x80:0x40; NR22_REG=0x52;
        NR23_REG=f; NR24_REG=0x80|(f>>8);
    }
    if((i&7)==4)tap(0x21,0x25);
    beat=(i+1)&63;
}
static void soundOn(void) {
    u8 i;
    NR52_REG=0x80; NR50_REG=0x66; NR51_REG=0xff; NR30_REG=0;
    for(i=0;i<16;i++)AUD3WAVE[i]=(i<8?i:15-i)*34;
    NR30_REG=0x80;
}
static void cell(u8 x,u8 y,u8 t,u8 p) {
    set_bkg_tile_xy(x,y,t);
    VBK_REG=1;set_bkg_tile_xy(x,y,p); VBK_REG=0;
}
static void line(u8 y,const char *s,u8 p) {
    u8 x,n=0;
    while(s[n])n++;
    x=(20-n)>>1;
    if(y && y<17)fill_bkg_rect(1,y,18,1,BLANK);
    else fill_bkg_rect(0,y,20,1,BLANK);
    while(*s)cell(x++,y,glyph(*s++),p==3?7:p);
}
static void word(u8 x,u8 y,const char *s,u8 p) {
    while(*s)cell(x++,y,glyph(*s++),p);
}
static void pic(u8 x,u8 y,u8 n,u8 p) {
    cell(x-1,y-1,n,p);cell(x,y-1,n+1,p);
    cell(x-1,y,n+2,p);cell(x,y,n+3,p);
}
static u8 count;
static void dot(u8 x,u8 y,u8 n,u8 p) {
    set_sprite_tile(count,n);set_sprite_prop(count,p);
    move_sprite(count,x+4,y+12);count++;
}
static void big(u8 x,u8 y,u8 n,u8 p) {
    dot(x-4,y-4,n,p);dot(x+4,y-4,n+1,p);
    dot(x-4,y+4,n+2,p);dot(x+4,y+4,n+3,p);
}
static void finish(void) {
    while(count<40)hide_sprite(count++);
    count=0;
}
static void scene(void) {
    DISPLAY_OFF;
    count=0;finish();
    fill_bkg_rect(0,0,20,18,BLANK);
    VBK_REG=1;fill_bkg_rect(0,0,20,18,0);VBK_REG=0;
}
static void present(void) {
    SHOW_BKG;SHOW_SPRITES;DISPLAY_ON;
}
static u8 twilight,level;
static void orchard(void) {
    u8 x,y,k;
    set_bkg_palette(0,2,twilight?autumn:garden);
    for(y=2;y<16;y++) {
        for(x=1;x<=18;x++){
            k=(x*17+y*31+x*y+level*7)&15;
            set_bkg_tile_xy(x,y,DUST+(k<3?k+1:0));
        }
        cell(0,y,y%5==3?PETAL:STEM,y%5==3?3:1);
        cell(19,y,y%5==0?PETAL:STEM,y%5==0?4:33);
    }
    for(x=0;x<20;x++){
        cell(x,1,x%6==1?PETAL:x%3?LEAF:VINE,x%6==1?2:(x&1?1:33));
        cell(x,16,SOIL,x&1?1:33);
    }
}
static void title(void) {
    u8 x,y;
    scene();
    orchard();
    for(y=0;y<4;y++)for(x=0;x<18;x++)cell(x+1,3+y,LOGO+18*y+x,3);
    line(0,"* POCKET ORCHARDS *",5);
    pic(4,9,APPLE,2);pic(16,9,GRAPE,4);
    pic(6,10,CAP,2);pic(14,10,CAP,4);
    line(12,"PICK EVERY FRUIT",6);
    line(14,"A / START  PLAY",3);
    line(17,"SELECT  SOUND ON",5);
    present();
}
static void titleMotion(void) {
    u8 i,h=(clock8>>2)&15;
    if(h>7)h=15-h;
    big(80,68+h,clock8&4?WING:BEE,0);
    for(i=0;i<5;i++){
        dot(56+i*5,72-i*3+h,BURST+((clock8>>3)+i)%2,1);
        dot(104-i*5,72-i*3+h,BURST+((clock8>>3)+i)%2,4);
    }
}
/* Gold fruit (first point on boards 2-5) stores one fresh kick.
   Each dusk board is reflected, with an extra fruit on the return trip. */
typedef struct {
    u8 budget,amount;
    u8 xy[20];
} Board;
static const Board course[] = {
    {3,5,{12,11, 14,7, 16,4, 12,9, 8,5, 4,9}},
    {3,6,{7,5, 6,11, 3,8, 12,5, 14,7, 17,10, 9,12}},
    {3,7,{14,10, 16,6, 10,4, 4,5, 6,10, 9,8, 3,12, 13,4}},
    {2,8,{10,8, 3,5, 6,5, 14,5, 17,5, 7,11, 13,11, 10,4, 4,9}},
    {2,9,{15,6, 17,11, 13,9, 10,12, 7,9, 4,11, 4,5, 8,4, 11,6, 17,4}}
};
static const char *const names[]={"PIPPIN PATH","STAR FALL","SIDEWINDER","CLOVER ARCH","CROWN GROVE"};
static u8 fx[10],fy[10],fruit[10],total,left,shots,chain,best,aces,baseBest;
static u8 kick,focus,flat,repeater,trailX[4],trailY[4],flash,popX,popY,stamp,capX,capY,capTone;
static u8 frame,comboWait,direct,used;
static i8 aim,dx,dy,spin;
static i16 px,py;
static u8 keys,press,state,from;
enum {TITLE,AIM,FLY,SPENT,CLEAR,WIN,PAUSE};
static void hud(void) {
    cell(0,0,26+level+1,5);word(1,0,"/5",5);
    word(4,0,"SHOT",6);cell(8,0,26+shots,7);
    word(10,0,"PIP",6);cell(13,0,26+left%10,7);
    if(left==10){cell(13,0,27,7);cell(14,0,26,7);}
    else cell(14,0,BLANK,7);
    word(15,0,"+",5);cell(16,0,26+chain/10,5);cell(17,0,26+chain%10,5);
    cell(19,0,kick?43:39,7);
}
static void bar(void) {
    if(state==AIM)line(17,"<> AIM   A FIRE",6);
    else if(focus)line(17,flat?"<> LOW  RELEASE B":"<> HIGH  RELEASE B",flat?4:5);
    else if(kick)line(17,"HOLD B TO AIM KICK",3);
    else if(level && fruit[0])line(17,"STAR REFILLS KICK",3);
    else line(17,"KICK SPENT",4);
}
static void ready(void) {
    state=AIM;
    px=320;py=480; repeater=comboWait=stamp=flash=focus=0;
    kick=1;
    hud();bar();
}
static void drawBoard(void) {
    u8 i;
    scene();orchard();
    for(i=0;i<total;i++)if(fruit[i])pic(fx[i]>>3,fy[i]>>3,fruit[i],fruit[i]==APPLE?2:fruit[i]==STAR?3:4);
    hud();bar();present();
}
static void load(void) {
    const Board *b=&course[level];
    u8 i,x;
    shots=b->budget-(twilight && level<3);
    left=total=b->amount+twilight;
    best=baseBest;
    chain=used=0;
    for(i=0;i<total;i++) {
        x=b->xy[i*2]*8;
        fx[i]=twilight?160-x:x;
        fy[i]=b->xy[i*2+1]*8;
        fruit[i]=!i && level?STAR:((i+level)%3?APPLE:GRAPE);
    }
    aim=twilight?-3:3;
    flat=0;
    ready();drawBoard();
    voice(1714,0x72,0);
}
static void pauseScreen(void) {
    scene();orchard();
    line(3,names[level],3);
    line(5,"PICK ALL THE FRUIT",6);
    line(7,"<> AIM    A FIRE",5);
    line(9,"HOLD B  SLOW TIME",5);
    line(10,"<> TURN   UP/DN ARC",5);
    line(11,"RELEASE B TO KICK",5);
    line(13,"STAR REFILLS KICK",3);
    line(15,"START  RESUME",6);line(17,"SELECT  RETRY",2);
    present();
}
static void results(void) {
    scene();orchard();
    line(3,twilight?"DUSK ORCHARD":"DAWN ORCHARD",5);
    line(5,state==SPENT?"OUT OF SHOTS":state==WIN?"HARVEST COMPLETE!":used==1?"ONE SHOT ACE!":"GROVE CLEAR!",state==SPENT?2:3);
    line(7,names[level],6);
    if(state==SPENT) {
        line(9,"LEFT TO PICK   ",2);cell(16,9,26+left%10,7);
        if(left==10)cell(15,9,27,7);
        line(11,"HOLD B THEN STEER",5);
        line(14,"A  RETRY",3);
        line(17,"START  HOW TO PLAY",6);
        tap(0x94,0x65);voice(1550,0xa5,0x2b);
    } else {
        line(9,"BEST CHAIN    ",5);cell(15,9,26+best/10,5);cell(16,9,26+best%10,5);
        line(11,"ACES    /5",3);cell(12,11,26+aces+(used==1),3);
        line(14,state==WIN?(twilight?"A  PLAY DAWN":"A  PLAY DUSK"):"A  NEXT GROVE",6);
        line(17,"SELECT  RETRY",2);
        voice(1798,0xa2,0);
    }
    frame=0;
    present();
}

/* Mirror trajectories explicitly so the dotted path and actual contacts agree. */
static void guide(i8 vx,i8 vy) {
    u8 i;
    i16 x=px,y=py;
    i8 sx=vx*6,sy=vy*6;
    for(i=0;i<14;i++) {
        x+=sx;y+=sy;
        if(x<56){x=112-x;sx=-sx;}
        if(x>584){x=1168-x;sx=-sx;}
        if(y<88){y=176-y;sy=-sy;}
        if(y>496)break;
        dot(x>>2,y>>2,((clock8>>2)-i)%6?BURST+1:BURST,focus?(flat?4:1):0);
    }
}
static void actors(void) {
    u8 i,x=px>>2,y=py>>2,t;
    big(x,y,(state==AIM?(clock8&32):(clock8&4))?BEE:WING,focus?(flat?4:1):0);
    if(state==AIM) {
        guide(aim,-6);
        return;
    }
    if(focus) {
        guide(spin*(flat?9:6),flat?-4:-6);
    }
    if(stamp) {
        big(capX,capY+(stamp>>3),CAP,capTone);
        stamp--;
    }
    if(flash) {
        t=17-flash;
        for(i=0;i<4;i++){
            dot(popX+(i&1?t:-t),popY+(i&2?t:-t),flash>6?BURST:BURST+1,i+1);
        }
        flash--;
    }
    for(i=1;i<4;i++)dot(trailX[i],trailY[i],i==1?BURST:BURST+1,kick?5:3);
}
static void collect(u8 x,u8 y) {
    u8 i,a,b;
    for(i=0;i<total;i++)if(fruit[i]) {
        a=fx[i]>x?fx[i]-x:x-fx[i];
        b=fy[i]>y?fy[i]-y:y-fy[i];
        if(a>11||b>11||a+b>17)continue;
        popX=fx[i];popY=fy[i];flash=16;comboWait=4;
        if(fruit[i]==STAR && !kick) {
            kick=1;bar();
        }
        fruit[i]=0;left--;chain++;
        if(chain>best)best=chain;
        fill_bkg_rect((popX>>3)-1,(popY>>3)-1,2,2,BLANK);
        voice(scale[chain+3],0xb2,0);tap(0x51,0x12);
        hud();
        if(!left){comboWait=22;focus=0;line(17,"FRUIT SWEEP!",3);}
    }
}
static void launch(void) {
    u8 i;
    state=FLY;chain=0;shots--;used++;
    dx=aim;dy=-6;
    frame=0;direct=0;
    for(i=0;i<4;i++){trailX[i]=80;trailY[i]=120;}
    tap(0xa1,0x33);voice(1400,0x93,0x16);
    hud();bar();
}
static void flyingInput(void) {
    u8 old=flat;
    if(kick && !focus && (press&J_B)) {
        focus=1;spin=dx<0?1:-1;
        voice(1740,0x73,0x1e);
        bar();
    }
    if(!focus)return;
    if(keys&J_LEFT)spin=-1;
    if(keys&J_RIGHT)spin=1;
    if(keys&J_DOWN)flat=1;
    if(keys&J_UP)flat=0;
    if(old!=flat)bar();
    if(!(keys&J_B)){
        dx=spin*(flat?9:6);dy=flat?-4:-6;
        stamp=24;capTone=flat?4:1;
        capX=px>>2;capY=(py>>2)+6;
        kick=focus=0;comboWait=3;
        voice(1530,0xa3,0x16);tap(0x71,0x31);
        hud();bar();
    }
}
static void flight(void) {
    u8 i,bounce=0;
    if(!left) {
        if(--comboWait==0) {
            state=level==4?WIN:CLEAR;
            results();
        }
        return;
    }
    flyingInput();
    if(comboWait){comboWait--;return;}
    if(focus && (++direct&7))return;
    for(i=3;i;i--){
        trailX[i]=trailX[i-1];trailY[i]=trailY[i-1];
    }
    trailX[0]=px>>2;trailY[0]=py>>2;
    px+=dx;py+=dy;
    if(px<56){px=112-px;dx=-dx;bounce=1;}
    if(px>584){px=1168-px;dx=-dx;bounce=1;}
    if(py<88){py=176-py;dy=-dy;bounce=1;}
    if(bounce){tap(0x52,0x25);voice(1630,0x72,0x2d);}
    if(py>496) {
        if(!shots){state=SPENT;results();}
        else {ready();voice(1390,0x64,0x1a);}
        return;
    }
    collect(px>>2,py>>2);
}
static void aimInput(void) {
    i8 was=aim;
    if(press&(J_LEFT|J_RIGHT))repeater=0;
    if(keys&(J_LEFT|J_RIGHT)) {
        if(!repeater){
            if((keys&J_LEFT) && aim>-9)aim--;
            if((keys&J_RIGHT) && aim<9)aim++;
            repeater=press&(J_LEFT|J_RIGHT)?13:5;
        } else repeater--;
    } else repeater=0;
    if(press&J_UP)aim=0;
    if(press&J_DOWN)aim=-aim;
    if(aim!=was)voice(1700+aim*12,0x61,0);
    if(press&J_A)launch();
}
static void update(void) {
    if(state==TITLE) {
        if(press&J_SELECT){
            muted=!muted;
            if(muted)NR52_REG=0;else soundOn();
            line(17,muted?"SELECT  SOUND OFF":"SELECT  SOUND ON",5);
        }
        if(press&(J_A|J_START))load();
        return;
    }
    if(press&J_SELECT){load();return;}
    if(state==PAUSE) {
        if(press&(J_A|J_START)){
            if(from==SPENT)load();
            else {state=from;drawBoard();}
        }
        return;
    }
    if((state==AIM||state==FLY||state==SPENT) && (press&J_START)){
        from=state;state=PAUSE;pauseScreen();return;
    }
    if(state==AIM){
        if(!clock8)line(17,"START  HOW TO PLAY",5);
        if(clock8==90 || (press&(J_LEFT|J_RIGHT|J_UP|J_DOWN)))bar();
        aimInput();return;
    }
    if(state==FLY){flight();return;}
    if(frame<80)frame++;
    if(state!=SPENT) {
        if(frame==7)voice(1849,0x92,0);
        if(frame==14)voice(1881,0x92,0);
        if(frame==21)voice(1923,0x95,0);
        if(frame==28 && state==WIN)voice(1949,0x95,0);
    }
    if(press&(J_A|J_START)){
        if(state==CLEAR) {
            level++;aces+=used==1;baseBest=best;
        } else if(state==WIN) {
            twilight=!twilight;level=aces=baseBest=0;
        }
        load();
    }
}
void main(void) {
    u8 old=0;
    DISPLAY_OFF;cpu_fast();
    setup();soundOn();
    state=TITLE;title();
    while(1) {
        vsync();clock8++;audio();
        keys=joypad();press=keys&~old;old=keys;
        update();
        if(state==TITLE)titleMotion();
        else if(state==AIM||state==FLY)actors();
        else if(state==WIN||state==CLEAR) {
            u8 i;
            for(i=0;i<10;i++)dot((i&1)?141:18,22+((clock8+i*11)%100),BURST,i%5);
        }
        finish();
    }
}
