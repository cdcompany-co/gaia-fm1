/* SPDX-License-Identifier: GPL-3.0-only */
/* GAIA - HIGHER CONSCIOUSNESS: Tarot | CDCompany
 * Original procedural illustrations; shared sine, ellipse and lotus primitives.
 * Card selection and animation are session-only; no project format changes. */
#ifndef GAIA_TAROT_H
#define GAIA_TAROT_H

#define TA_INK RGB(15, 15, 37)
#define TA_GOLD RGB(216, 158, 69)
#define TA_CREAM RGB(251, 227, 171)
#define TA_CLAY RGB(178, 69, 41)
#define TA_LEAF RGB(94, 145, 70)
#define TA_SKIN RGB(213, 143, 91)
#define TA_WATER RGB(67, 143, 169)
#define TA_N 3

static uint8_t ta_card, ta_auto;
static uint32_t ta_phase;
static int32_t ta_energy;

UI_SMALL static void gaia_tarot_select(int32_t s)
{
    int32_t n = (int32_t)ta_card + s % TA_N;
    ta_card = (uint8_t)((n + TA_N) % TA_N);
    ta_auto = 0;
    ta_since = fm1_ms;
}

UI_SMALL static void gaia_tarot_auto(int32_t s)
{
    ta_auto = s > 0;
    ta_since = fm1_ms;
}

UI_SMALL static void gaia_tarot_update(void)
{
    int32_t t = clamp(vs.lvl[4], 0, 1000);
    if (t > ta_energy) ta_energy += (t - ta_energy + 3) / 4;
    else ta_energy -= (ta_energy - t + 15) / 16;
    ta_phase += 3u + (uint32_t)ta_energy / 180u;
    if (ta_auto && fm1_ms - ta_since >= 14000u) {
        ta_card = (uint8_t)((ta_card + 1u) % TA_N);
        ta_since = fm1_ms;
    }
}

/* Compact inked polygons: the vertices are byte coordinates, not bitmaps.
 * Scanline fill uses a small intersection array; outline follows the same path. */
UI_SMALL static void ta_poly(const uint8_t *p, int32_t n, uint16_t c)
{
    int32_t y, i, j, k, lo=240, hi=0, a[32];
    for(i=0;i<n;i++){if(p[2*i+1]<lo)lo=p[2*i+1];if(p[2*i+1]>hi)hi=p[2*i+1];}
    if(hi+cv_oy<0 || lo+cv_oy>=(int32_t)cv_h)return;
    lo=clamp(lo,-cv_oy,-cv_oy+(int32_t)cv_h);
    hi=clamp(hi,-cv_oy,-cv_oy+(int32_t)cv_h);
    for(y=lo;y<hi;y++){
        k=0;
        for(i=0,j=n-1;i<n;j=i++){
            int32_t x0=p[2*j],y0=p[2*j+1],x1=p[2*i],y1=p[2*i+1],v;
            if((y0>y)==(y1>y))continue;
            v=x0+(x1-x0)*(y-y0)/(y1-y0);
            if(k<32){int32_t t=k++;while(t&&a[t-1]>v){a[t]=a[t-1];t--;}a[t]=v;}
        }
        for(i=0;i+1<k;i+=2) cv_rect(a[i],y,a[i+1]-a[i]+1,1,c);
    }
    for(i=0,j=n-1;i<n;j=i++)cv_line(p[2*j],p[2*j+1],p[2*i],p[2*i+1],TA_INK);
}
#define TPOL(c,...) do {static const uint8_t p[]={__VA_ARGS__};ta_poly(p,sizeof(p)/2,c);}while(0)
#define TSKY RGB(96,171,200)
#define TSAND RGB(237,170,93)
#define THAIR RGB(231,182,51)
#define TSWATH RGB(166,116,172)

UI_SMALL static void ta_e(int32_t x,int32_t y,int32_t rx,int32_t ry,uint16_t c)
{
    vis_ellipse(x,y,rx+1,ry+1,TA_INK);vis_ellipse(x,y,rx,ry,c);
}
/* Exactly eight eight-pointed stars total: one large and seven small.
 * No star-like border ornaments or extra sky particles. */
UI_SMALL static void ta_star(int32_t x,int32_t y,int32_t r,uint16_t c)
{
    uint8_t p[32];uint32_t i;
    for(i=0;i<16;i++){
        int32_t d=(i&1)?r*2/5:r;
        p[i*2]=(uint8_t)(x+icos(i*64u+768u)*d/32768);
        p[i*2+1]=(uint8_t)(y+isin(i*64u+768u)*d/32768);
    }
    ta_poly(p,16,c);
}
UI_SMALL static void ta_cloud(int32_t x,int32_t y)
{
    ta_e(x-9,y+3,12,9,TA_CREAM);ta_e(x+10,y+3,12,9,TA_CREAM);
    ta_e(x,y-2,15,10,TA_CREAM);
    vis_ellipse(x,y+6,16,7,TA_CREAM);
}
/* Winged guardian emblems: human, eagle, bull and lion, in corner clouds. */
UI_SMALL static void ta_guard(int32_t x,int32_t y,uint32_t kind)
{
    int32_t k,i;
    ta_cloud(x,y+4);
    for(k=-1;k<=1;k+=2){
        for(i=0;i<5;i++) {
            int32_t ex=x+k*(12+i*2),ey=y-12+i*3;
            cv_line(x+k*4,y+5,ex,ey,TA_INK);
            cv_line(x+k*5,y+4,ex,ey+1,TA_GOLD);
        }
    }
    if(kind==3){for(i=0;i<8;i++)ta_e(x+icos(i*128u)*9/32768,y+isin(i*128u)*9/32768,4,4,TA_CLAY);}
    if(kind==1){
        ta_e(x,y-1,7,8,TA_CREAM);
        cv_line(x+3,y,x+12,y+3,TA_INK);cv_line(x+12,y+3,x+5,y+6,TA_INK);
        cv_rect(x+5,y+2,5,3,TA_GOLD);cv_pset(x+2,y-2,TA_INK);
    }else{
        ta_e(x,y,7,8,kind==2?TA_CLAY:TSAND);
        if(kind==2){for(k=-1;k<=1;k+=2){cv_line(x+k*4,y-5,x+k*10,y-9,TA_INK);cv_line(x+k*10,y-9,x+k*11,y-15,TA_INK);cv_line(x+k*5,y-5,x+k*11,y-10,TA_CREAM);}}
        if(kind!=0)ta_e(x,y+4,4,3,TA_GOLD);
        cv_pset(x-3,y-1,TA_INK);cv_pset(x+3,y-1,TA_INK);
        cv_line(x-2,y+4,x+2,y+4,TA_INK);
    }
}
UI_SMALL static void ta_star_scene(void)
{
    static const uint8_t xy[14]={44,35,77,49,169,35,194,54,42,65,77,77,169,77};
    int32_t i,x,y,j,r; uint16_t water=RGB(59,136,172),grass=RGB(130,154,69);
    cv_rect(17,22,206,180,TSKY);
    ta_star(121,43,20+ta_energy/400,mix565(THAIR,TA_CREAM,ta_energy/8));
    for(i=0;i<(int32_t)(sizeof(xy)/2);i++)ta_star(xy[i*2],xy[i*2+1],9,RGB(255,247,222));
    /* Hills, sloping green bank, pool and flowing overland water. */
    TPOL(RGB(114,112,151),17,119,33,110,47,116,62,100,83,119,100,110,122,123,150,116,177,101,205,114,223,108,223,201,17,201);
    TPOL(grass,17,137,48,128,81,132,100,122,134,120,152,107,170,116,196,114,223,121,223,201,17,201);
    ta_e(67,173,48,24,water);
    for(i=0;i<4;i++){
        r=9+i*8+(int32_t)(ta_phase/10u%5u);
        for(j=0;j<360;j+=16){
            uint32_t a=(uint32_t)j*1024u/360u;
            x=61+icos(a)*r/32768;y=167+isin(a)*r/85000;
            cv_pset(x,y,TA_CREAM);
        }
    }
    for(i=0;i<55;i++){x=20+(i*53)%199;y=131+(i*29)%67;if(x>119||y<145)cv_pset(x,y,RGB(70,103,47));}
    /* A kneeling water bearer, in profile, one foot at the pool and one knee on earth. */
    TPOL(TSAND,117,126,105,126,91,133,75,126,68,129,66,141,77,151,86,158,73,170,65,173,65,177,78,177,93,164,99,156,95,143,111,150,129,148);
    TPOL(TSAND,126,122,142,125,155,137,161,153,153,163,142,164,143,174,153,181,150,186,135,184,128,176,131,160,118,151,112,138);
    TPOL(TSAND,109,88,119,85,132,92,140,104,139,118,132,128,137,138,125,150,109,145,102,135,107,124,106,115,101,106);
    /* Hair and face profile. */
    TPOL(THAIR,105,70,112,67,124,67,134,70,136,82,132,91,137,104,127,108,118,95,109,89,103,81);
    TPOL(TSAND,107,72,116,69,123,73,126,82,120,89,122,96,111,95,109,88,102,86,102,83,98,81,104,77);
    cv_pset(107,78,TA_INK);cv_line(104,85,109,86,TA_INK);
    for(i=0;i<4;i++)cv_line(126+i*2,72+i,125+i*2,89+i*3,TA_INK);
    /* Extended arms and tilted pitchers, left into pool, right onto land. */
    TPOL(TSAND,105,97,112,102,101,117,91,126,69,137,63,143,56,139,64,131,84,118,95,105);
    TPOL(TSAND,131,94,139,96,148,107,155,118,171,132,179,133,180,140,170,143,162,138,146,129,136,117,128,105);
    ta_e(57,142,10,8,TA_CLAY);ta_e(179,142,10,8,TA_CLAY);
    cv_line(49,140,43,146,TA_INK);cv_line(49,142,43,148,TA_GOLD);
    cv_line(186,142,192,148,TA_INK);cv_line(186,144,192,150,TA_GOLD);
    for(i=0;i<3;i++) {
        cv_line(43+i,148,48+i,155,water);cv_line(48+i,155,52+i,166,water);
        cv_line(191+i,149,187+i,167,water);cv_line(187+i,167,170+i,198,water);
        if(ta_energy>60)cv_pset(48+i,155+(ta_phase/4u+i*5)%10u,TA_CREAM);
    }
    cv_line(113,111,119,113,TA_INK);cv_line(119,113,123,109,TA_INK);
    cv_pset(119,126,TA_INK);
    /* Small tree and bird from the traditional symbolism. */
    cv_line(204,130,204,86,TA_INK);cv_line(205,125,212,95,TA_INK);
    for(i=0;i<5;i++)ta_e(196+i*4,97-(i&1)*7,5,7,grass);
    cv_line(199,83,204,80,TA_INK);cv_line(204,80,209,83,TA_INK);
}
UI_SMALL static void ta_world_scene(void)
{
    int32_t i,x,y,k;uint32_t a;uint16_t green=RGB(114,150,63);
    cv_rect(17,22,206,180,TSKY);
    /* Oval laurel with layered leaves and red ribbon knots. */
    for(i=0;i<48;i++){
        a=i*1024u/48u;
        x=120+icos(a)*63/32768;y=112+isin(a)*80/32768;
        ta_e(x,y,9,8,RGB(65,95,39));
        vis_ellipse(x+icos(a+90u)*4/32768,y+isin(a+90u)*4/32768,5,6,green);
        cv_line(x-2,y+3,x+2,y-3,TA_INK);
    }
    for(k=0;k<2;k++){y=k?191:34;ta_e(120,y,7,5,TA_CLAY);
        cv_line(107,y-5,132,y+5,TA_CLAY);cv_line(108,y+5,132,y-5,TA_CLAY);}
    ta_guard(39,43,0);ta_guard(201,43,1);ta_guard(39,181,2);ta_guard(201,181,3);
    /* Crossed legs, curved torso and outstretched hands holding two wands. */
    TPOL(TSAND,115,118,128,119,134,133,128,145,112,159,98,176,94,180,87,178,88,173,101,154,110,138);
    TPOL(TSAND,123,118,138,125,137,139,148,148,154,147,155,151,148,156,139,154,125,145,117,134);
    TPOL(TSAND,112,71,123,68,133,75,138,85,133,96,129,103,132,112,138,125,128,137,115,136,104,127,109,114,107,103,101,94,102,81);
    TPOL(TSAND,105,79,98,84,88,99,76,111,73,116,78,120,85,116,100,104,113,89);
    TPOL(TSAND,130,79,141,84,149,99,162,109,169,111,168,117,159,118,143,109,129,94);
    ta_e(121,62,12,15,TA_CLAY);ta_e(120,65,9,12,TSAND);
    cv_line(116,64,119,65,TA_INK);cv_line(123,65,126,63,TA_INK);cv_pset(121,71,TA_INK);
    for(i=0;i<5;i++)cv_pset(111+i*4,52+(i&1)*2,THAIR);
    for(k=-1;k<=1;k+=2){
        x=120+k*46;
        cv_rect(x-2,99,4,32,TA_INK);cv_rect(x-1,100,2,30,TA_CREAM);
        ta_e(x,99,2,2,TA_GOLD);ta_e(x,131,2,2,TA_GOLD);
    }
    /* The flowing lavender sash wraps the figure and curls around the crossed legs. */
    TPOL(TSWATH,134,72,141,66,148,67,151,62,153,72,147,82,138,88,127,102,114,116,113,123,124,130,133,140,132,151,123,164,115,167,119,158,122,148,120,140,107,131,103,122,110,108,124,96);
    cv_line(142,75,130,90,TA_CREAM);cv_line(129,94,117,110,TA_CREAM);
    cv_line(109,122,125,137,TA_CREAM);cv_line(127,141,125,155,TA_CREAM);
    /* Subtle breathing of the wreath's gold highlights (not added stars). */
    for(i=0;i<8;i++){a=ta_phase+i*128u;x=120+icos(a)*63/32768;y=112+isin(a)*80/32768;vis_ellipse(x,y,2,2,mix565(TA_GOLD,TA_CREAM,ta_energy/5));}
}
UI_SMALL static void ta_wheel_scene(void)
{
    uint32_t a,i;int32_t x,y,px,py;uint16_t ochre=RGB(231,154,51),blue=RGB(63,116,171);
    cv_rect(17,22,206,180,TSKY);
    ta_guard(39,43,0);ta_guard(201,43,1);ta_guard(39,181,2);ta_guard(201,181,3);
    for(i=0;i<4;i++){x=(i&1)?201:39;y=(i&2)?191:53;cv_rect(x-7,y,15,8,TA_INK);cv_rect(x-6,y+1,6,6,TA_CREAM);cv_rect(x+1,y+1,6,6,TA_CREAM);}
    /* Serpent descends on the left and a red jackal rises on the right. */
    px=47;py=66;
    for(i=0;i<23;i++){
        x=47+isin(i*126u+ta_phase)*8/32768;y=66+i*4;
        cv_line(px,py,x,y,TA_INK);cv_line(px+1,py,x+1,y,THAIR);cv_line(px+2,py,x+2,y,THAIR);px=x;py=y;
    }
    ta_e(px,py+1,4,5,THAIR);cv_pset(px-1,py,TA_INK);
    TPOL(TA_CLAY,153,160,166,155,176,138,177,114,180,102,188,93,185,79,191,87,199,87,201,99,193,102,192,118,189,142,177,160,163,173,137,175,129,166);
    cv_pset(193,94,TA_INK);
    /* Golden wheel: rotating spokes and alternating glyphs, concentric rims. */
    ta_e(120,116,58,58,ochre);ku_ring(120,116,51,TA_INK);ku_ring(120,116,36,TA_INK);
    for(i=0;i<8;i++){
        a=ta_phase+i*128u;
        x=120+icos(a)*35/32768;y=116+isin(a)*35/32768;
        cv_line(120,116,x,y,TA_INK);
        x=120+icos(a)*44/32768;y=116+isin(a)*44/32768;
        if(i&1){cv_line(x-3,y+4,x+3,y-4,TA_INK);cv_line(x-3,y-3,x+3,y+3,TA_INK);}
        else{
            static const char *const glyph[4]={"T","A","R","O"};
            cv_text(x-text_w(&FONT_S,glyph[i/2])/2,y-8,&FONT_S,glyph[i/2],TA_INK);
        }
    }
    ta_e(120,116,10,10,mix565(ochre,TA_CREAM,ta_energy/5));
    ku_ring(120,116,6,TA_INK);
    /* Blue sphinx above the wheel, with striped headdress and sword. */
    TPOL(blue,99,71,102,57,113,52,130,54,139,65,144,68,142,75,130,76,120,68,111,76,96,76);
    TPOL(blue,109,42,113,34,124,33,132,40,133,55,126,61,116,60,110,53);
    for(i=0;i<4;i++)cv_line(111,40+i*3,130,40+i*3,TA_CREAM);
    ta_e(120,49,6,7,blue);cv_pset(118,48,TA_INK);cv_pset(123,48,TA_INK);
    cv_line(134,65,155,37,TA_INK);cv_line(135,65,156,37,TA_CREAM);
    cv_line(130,57,142,66,TA_GOLD);
}
UI_SMALL static void gaia_tarot_draw(void)
{
    static const char *const names[TA_N]={"THE STAR","THE WORLD","WHEEL OF FORTUNE"};
    static const char *const nums[TA_N]={"XVII","XXI","X"};
    /* Plain warm paper frame; no corner stars or additional sky motifs. */
    cv_rect(0,0,240,240,TA_INK);
    cv_rect(12,20,216,184,TA_CREAM);
    cv_rect(15,22,210,180,TA_INK);
    if(ta_card==0)ta_star_scene();
    else if(ta_card==1)ta_world_scene();
    else ta_wheel_scene();
    cv_rect(12,20,216,2,TA_CREAM);cv_rect(12,202,216,2,TA_CREAM);
    cv_rect(12,20,5,184,TA_CREAM);cv_rect(223,20,5,184,TA_CREAM);
    cv_text(120-text_w(&FONT_S,nums[ta_card])/2,2,&FONT_S,nums[ta_card],TA_CREAM);
    cv_text(120-text_w(&FONT_S,names[ta_card])/2,207,&FONT_S,names[ta_card],TA_CREAM);
    cv_text(4,223,&FONT_S,"K1 CARD",TA_GOLD);
    cv_text(236-text_w(&FONT_S,"K2 AUTO"),223,&FONT_S,"K2 AUTO",ta_auto?TA_LEAF:TA_GOLD);
}
#undef TPOL
#undef TSKY
#undef TSAND
#undef THAIR
#undef TSWATH
#undef TA_INK
#undef TA_GOLD
#undef TA_CREAM
#undef TA_CLAY
#undef TA_LEAF
#undef TA_SKIN
#undef TA_WATER
#endif
