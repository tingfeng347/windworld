#pragma once
#include "meridian.hpp"

namespace caravan {
inline void camel(){
    // One pack animal at the resting place. Its bell, bridle and head share
    // the flex of the upper neck. Keep the hooves and load firmly grounded.
    V base=center(22)+V{-4.73,0,.09};
    Scope root(move(base));
    for(int i=-2;i<=2;i++)block(Z*(.769*i),.682);
    orb({0,1.587,-.113},{.528,.563,1.306},Wheat,21);
    orb({0,1.996,-.271},{.488,.616,.764},Wheat,19,.901);
    orb({0,1.49,-.887},{.483,.573,.524},Wheat,17);
    orb({0,1.51,.721},{.456,.613,.49},Wheat,17);
    cord({0,1.696,-1.26},{0,1.67,-1.54},{0,.864,-1.369},{.16,.851,-1.724},.068,Wheat,16,6,.81,.041);
    orb({.16,.763,-1.734},{.114,.203,.073},Leather,9);
    for(float s:signs){
        for(int k=0;k<2;k++){
            float rear=k?-1:1;
            V hip={s*.287f,1.498f,rear*.812f};
            V knee={s*.319f,.768f,rear*.886f+.068f*s};
            V ankle={s*.341f,.261f,rear*.887f+.129f*rear*s};
            rod(hip,knee,.213,Wheat,11,.971,.099);
            orb(hip-Y*.209,{.204,.366,.219},Wheat,12);
            orb(knee,{.128,.127,.139},Wheat,10,.804);
            rod(knee,ankle,.093,Wheat,10,.887,.081);
            orb(ankle,{.097,.118,.121},Wheat,9);
            rod(ankle,ankle-Y*.149+Z*.035,.084,Leather,8,.789,.128);
            for(float t:signs)orb(ankle+X*.068*t-Y*.174+Z*.081,{.091,.096,.171},Leather,10,.704);
        }
        V a={s*.523f,1.491f,-.164f};
        box(a,{.117,1.213,1.63},Rug);
        for(int j=0;j<11;j++){
            V step=a+X*s*.066+Z*(j-5)*.145;
            V q=step-Y*.475;
            ribbon(q-Y*.117,q+Z*.063,q+Y*.121,q-Z*.063,j%2?Chalk:Calico);
            rod(q-Y*.116,q-Y*.246,.026,Brass,6);
            ball(q-Y*.258,.045,j%2?Lapis:Calico,7);
        }
        for(int j=0;j<2;j++){
            V load=a+X*s*.184+Z*(j?-.41:.387)+Y*.107;
            box(load,{.344,.739,.655},j?Timber:Lapis);
            for(float t:signs){
                box(load+Z*t*.184,{.384,.782,.044},Leather);
                box(load+Y*t*.28,{.367,.058,.682},Weave);
                disc(load+X*s*.194+Z*t*.179,X,.063,.035,Brass,10);
            }
            rod(load+Y*.449-Z*.293,load+Y*.449+Z*.293,.129,Weave,9);
        }
        cord(a+X*s*.031+Z*.636,a+Y*.871+X*s*.197+Z, {s*.39f,2.491,.436},{0,2.394,.312},.042,Leather,12,6);
        V top={s*.259f,2.384f,-.34f};
        rod(top-Z*.461,top+Z*.592,.242,Lapis,12);
        for(float t:signs)disc(top+Z*t*.329,Z,.267,.076,Leather,12);
    }
    rod({-.459,2.573,.06},{.459,2.573,.06},.161,Rug,12);
    {
        Scope nod({},127);
        V neck={0,1.751,.955},head={0,2.893,1.696};
        auto line=[&](float u){
            return cubic(neck,neck+Z*.736+Y*.168,head-Y*.412-Z*.082,head,u);
        };
        strand(20,13,line,[](float v){return .321f-.249f*v+.113f*v*v;},Wheat);
        for(int j=0;j<11;j++){
            V tuft=line(.214f+j*.069f);
            orb(tuft-Z*.167+Y*.072,{.114,.104,.112},Leather,7,.911);
        }
        orb(head,{.226,.269,.348},Wheat,16);
        orb(head-Y*.067+Z*.269,{.211,.177,.292},Wheat,13,1.098);
        orb(head-Y*.076+Z*.456,{.211,.139,.143},Weave,14,.872);
        cord(head+V{-.164,-.147,.501},head+V{-.076,-.121,.619},
             head+V{.116,-.119,.618},head+V{.163,-.149,.505},.013,Leather,8,4);
        for(float s:signs){
            V ear=head+X*.139*s+Y*.17-Z*.126;
            V tip=ear+X*s*.106-Z*.061+Y*.209;
            rod(ear,tip,.091,Wheat,9,.923,.033);
            rod(ear+Z*.051,tip+Z*.029,.041,Dawn,7,.771,.009);
            V eye=head+X*s*.193+Y*.059+Z*.115;
            orb(eye,{.042,.061,.071},Velvet,10);
            ball(eye+Y*.028+Z*.023+X*s*.034,.015,White,6);
            filament(eye+Y*.061-Z*.052,eye+Y*.079+Z*.054,.019,Leather);
            orb(head-Y*.038+Z*.561+X*s*.119,{.049,.026,.013},Leather,8);
            cord(ear,head+X*s*.274-Y*.132,head+X*s*.227-Y*.11+Z*.31,head+X*s*.172+Z*.38,.025,Rug);
        }
        torus(head-Y*.046+Z*.384,Z,.199,.024,Rug,17,6);
        V cinch=line(.47);
        V axis=norm(line(.56)-line(.4));
        disc(cinch,axis,.233,.133,Lapis,14);
        torus(cinch+axis*.066,axis,.239,.022,Brass,15,5);
        V bell=cinch-Y*.396+Z*.218;
        filament(cinch,bell,.032,Leather);
        lathe(bell,Y,{{.144,-.098},{.121,-.067},{.117,.04},{.097,.109},{.029,.154}},Brass,13);
        ball(bell-Y*.098,.048,Metal,8);
    }
}
inline void camp(){
    camel();
    V p=center(22)+V{2.61,0,4.348};
    meridian::carpet(p+Y*.061,.33,3.128,3.48,Rug);
    for(int i=0;i<3;i++){
        V q=p+X*(i-1)*.777+Z*.51;
        if(!clearAt(q,.51))continue;
        block(q,.411);
        rod(q-Y*.037,q+Y*.41,.408,Leather,12,1,.363);
        orb(q+Y*.406,{.387,.159,.387},i==0?Rug:Lapis,12);
        rim(q+Y*.387,Y,.392,.036,.071,Brass,15);
    }
    V post=center(22)-X*2.71+Z*3.03;
    if(clearAt(post,.31)){
        block(post,.143);
        rod(post,post+Y*2.03,.14,Timber,8);
        lantern(post+Y*2.24,1.18);
        for(int i=0;i<4;i++)torus(post+Y*(1.13+i*.091),Y,.146,.042,Weave,12,5);
    }
}
inline void fruitTree(){
    V base=center(3)+V{-5.11,0,-1.51};
    block(base,.648);
    lathe(base,Y,{{.752,.02},{.881,.483},{.955,.546},{.919,.697},{.774,.723},{.691,.61}},Jade,14);
    rim(base+Y*.526,Y,.971,.061,.118,Brass,16);
    V fork=base+Y*2.41+X*.249;
    rod(base,fork,.351,Bark,9,.826,.257);
    for(int i=0;i<9;i++){
        V d=az(T*i/9),end=fork+d*rnd(1.31,2.48)+Y*rnd(1.15,3.14);
        V elbow=mixLinear(fork,end,.5f)-Y*.399;
        rod(fork-Y*.241,elbow,.156,Bark,7,.98,.096);
        rod(elbow,end,.097,Bark,7,.84,.051);
        scatter(Thicket,end,i,1.317,.932,.931);
        for(int j=0;j<5;j++){
            V p=end+az(j*2.384+i)*rnd(.46,1.46)-Y*rnd(.24,.681);
            float r=rnd(.139,.245);
            filament(end,p,.027,Sprig);
            orb(p,{r,r,r},j%3?Vermilion:Rose,9);
            rod(p-Y*r*.88,p-Y*r*1.263,r*.156,Leather,6,.925,r*.316);
            V t=cross(Y,d);
            for(float sign:signs)blade(p+Y*r,p+d*.49+t*.17*sign,t*.115,.229,Moss);
        }
        if(i%3==0)lantern(end-Y*1.03,.73);
    }
    meridian::roundel(center(3)+Y*.037,2.379,12,Rug);
    // Ripening fruit and woven reed baskets under the tree.
    for(int i=0;i<3;i++){
        V q=base+X*(1.41f+i*.657f)+Z*(.096f-i*.247f);
        if(!clearAt(q,.32))continue;
        block(q,.366);
        for(int j=0;j<6;j++)torus(q+Y*(.07+j*.092),Y,.326+j*.026,.057,j%2?Timber:Weave,11,5);
        for(int k=0;k<16;k++){
            V p=q+az(k*2.4f)*(.391f*k/16)+Y*(.626f-.131f*k/16);
            ball(p,.118,k%3?Vermilion:Dapple,6);
        }
    }
}
inline void spillway(){
    V c=center(12)-X*5.936-Z*.237;
    for(float sign:signs){
        V p=c+Z*sign*3.42;
        block(p,.537);
        for(int i=0;i<6;i++)box(p+Y*(.563+1.127*i),{1.03,1.118,1.13},i%2?Clay:Brick);
        for(float h:{.376f,1.113f,4.541f,6.356f})box(p+Y*h,{1.241,.269,1.342},h>3?Brass:Lapis);
        rod(p+Y*6.74,p+Y*8.42,.784,Jade,9,1,.074);
        ball(p+Y*8.39,.212,Light);
        lantern(p+X*.708+Y*3.41,1.273);
    }
    beam(c+Y*5.358-Z*3.387,c+Y*5.358+Z*3.387,.592,Timber);
    beam(c+Y*6.391-Z*3.953,c+Y*6.391+Z*3.953,.318,Timber);
    for(int i=-3;i<=3;i++){
        V p=c+Z*i*.716;
        box(p+Y*4.873,{.318,2.391,.681},i%2?Timber:Plank);
        for(float h:{3.94f,5.79f})disc(p+X*.18+Y*h,X,.091,.092,Brass,9);
    }
    V hub=c+Y*5.09;
    disc(hub,X,.27,1.96,Metal);
    for(float s:signs){
        V pulley=hub+Z*2.56*s;
        disc(pulley+Y*1.29,X,.453,.733,Copper,16);
        V chain=pulley+X*.436-Y*1.323;
        for(int k=0;k<12;k++)torus(chain+Y*k*.229,k%2?Z:X,.166,.043,Brass,8,5);
    }
    Scope flywheel({},spin(hub,.57,X,5));
    V face=hub+X*.84;
    torus(face,X,1.306,.103,Brass,29,7);
    torus(face,X,.934,.073,Copper,24,6);
    for(int j=0;j<10;j++){
        float a=j*T/10;
        V d=Y*cosf(a)+Z*sinf(a);
        rod(face,face+d*1.46,.052,Copper,7);
        ball(face+d*1.49,.113,Brass,8);
    }
    disc(face,X,.418,.329,Lapis,16);
    ball(face+X*.191,.211,Light);
}
inline void inscriptions(){
    V c=center(13);
    for(int i=0;i<5;i++){
        float a=-1.48f-.344f*i;
        V d=az(a),x=cross(d,Y),p=c+d*(4.723f+.47f*cosf(i*2));
        if(!clearAt(p,.683))continue;
        block(p,.637);
        float h=3.61f+1.43f*sinf(i*1.13f);
        box(p+Y*h*.5,{1.13,h,.648},Brick,1,x,Y,-d);
        for(float v:{.268f,h-.248f})box(p+Y*v,{1.268,.322,.8},Sand,.931,x,Y,-d);
        V face=p-d*.332+Y*h*.624;
        disc(face,-d,.387,.081,Lapis,10);
        torus(face-d*.043,d,.386,.053,Brass,12,6);
        for(int j=0;j<8;j++){
            V q=face-d*.097;
            float a=(j*2.399f+i*.22f);
            V t=x*cosf(a)+Y*sinf(a);
            rod(q,q+t*(j%2?.178:.31),.038,j%2?Jade:Chalk,5);
        }
        for(int j=0;j<4;j++){
            V q=p-d*.336+Y*(.711+j*.27);
            for(float s:signs)rod(q+Y*.081,q+x*s*(.26f+.075f*cosf(i+j))-Y*.096,.029,i%2?Chalk:Brass,6);
        }
        lamp(p-d*.451+x*.564,1.21);
    }
}

inline void pottery(){
    V c=center(16),centerpiece=c-X*3.814-Z*2.83;
    block(centerpiece,1.18);
    disc(centerpiece+Y*.22,Y,1.15,.44,Clay,16);
    rod(centerpiece+Y*.268,centerpiece+Y*1.01,.241,Timber,12);
    {
        Scope clay({},spin(centerpiece,.713,Y));
        V p=centerpiece+Y*1.02;
        disc(p,Y,1.24,.184,Timber,24);
        rim(p,Y,1.25,.066,.133,Brass,24);
        V q=p+Y*.113;
        lathe(q,Y,{{.56,0},{.68,.16},{.61,.293},{.92,.83},{.946,1.146},
          {.771,1.512},{.389,1.87},{.43,2.14},{.402,2.213},{.312,2.18},{.273,1.86}},Tile,26);
        disc(q+Y*1.845,Y,.28,.061,Shadow,19);
        for(float h:{.196f,.936f,1.202f,2.127f})torus(q+Y*h,Y,h>2?.422:h<.6?.675:.952,.046,Brass,24,6);
        for(int i=0;i<22;i++){
            V d=az(i*T/22),x=cross(d,Y);
            V p=q+d*.945+Y*.936;
            ribbon(p+x*.093,p+Y*.263,p-x*.093,p-Y*.242,i%2?Lapis:Chalk);
        }
        for(float s:signs){
            cord(q+X*.383*s+Y*1.851,q+X*1.36*s+Y*1.971,q+X*1.467*s+Y*1.166,q+X*.956*s+Y*1.017,.106,Copper,13,7);
        }
    }
    V cove=c-Z*5.83;
    for(float s:signs){
        V p=cove+X*2.28*s;
        block(p,.21);
        rod(p,p+Y*4.02,.137,Timber,7);
        lantern(p+Y*4.174,.84);
    }
    for(int k=0;k<3;k++){
        V p=cove+Y*(.45+k*1.38);
        beam(p-X*2.56,p+X*2.56,.727,Timber,Y,.154);
        for(int j=0;j<5;j++){
            V pos=p+X*(j-2)*.853;
            float r=rnd(.63,.91);
            scatter(ClayPot,pos+Y*.09,j,r,r*.986,.741+.24*j/5);
        }
    }
    for(int i=0;i<32;i++){
        V p=c+az(i*2.398)*rnd(2.29,6.03)+Y*.055;
        V x=az(i),z=cross(Y,x);
        int pigment[]={Tile,Lapis,Chalk,Clay,Brick};
        ribbon(p+x*.113,p+z*.141,p-x*rnd(.183,.415)+Y*.048,p-z*.212,pigment[i%5]);
        rod(p+z*.14,p-x*.243+Y*.047,.017,Brass,5);
    }
}
inline void lanternCourt(){
    V c=center(17);
    for(int i=0;i<24;i++){
        V radial=az(T*i/24);
        V q=c+radial*6.881;
        if(clearAt(q,.451)&&i%3!=2){
            block(q,.38);
            rod(q,q+Y*9,.412,Clay,11,.728,.291);
            for(float h:{.46f,7.82f,8.68f})disc(q+Y*h,Y,.54,.27,Brass,11);
        }
        V join=q+Y*8.89;
        rod(join,c+Y*8.89+az(T*(i+1)/24)*6.881,.34,Brick,9);
        V tip=c+Y*11.71+radial*3.331;
        beam(join,tip,.136,Brass);
        if(i%2==0){
            ribbon(join,join+az(T*(i+6)/24)*1.542,tip+az(T*(i+6)/24)*.72,tip,i%4?Rug:Lapis);
            float h=1.37f+.811f*cosf(i*2.26f);
            filament(tip,tip-Y*h,.042,Weave);
            lantern(tip-Y*h,1.37);
        }
    }
    torus(c+Y*11.71,Y,3.332,.176,Brass,34,7);
    torus(c+Y*11.58,Y,3.15,.066,Light,34,6);
}
inline void sentinel(int index,float radius,float angle){
    V dir=az(angle),p=center(index)+dir*radius;
    if(!clearAt(p,1.39))throw std::logic_error("guard position blocked");
    block(p,1.51);
    Scope seated(move(p)*turn(Y,angle+Pi));
    for(int i=0;i<3;i++){
        float w=3.47f-.26f*i;
        box(Y*(.21+.409*i),{w,.418f,w},i==1?Clay:Brick);
    }
    box({0,2.152,-.432},{2.511,1.966,1.729},Clay);
    box({0,4.251,-1.031},{2.431,5.72,.898},Brick);
    // Seated falcon guardian carved as part of the arcade. Inlaid collar
    // and a stepped fan of wings stand out against the red sandstone.
    lathe({0,2.91,0},Y,{{1.04,0},{.98,.67},{1.052,1.684},{1.39,2.478},{.87,2.91},{.587,2.964}},Dune,19);
    for(float side:signs){
        V foot={.637f*side,1.443f,1.036f};
        orb(foot,{.481,.328,.726},Dune,12);
        rod(foot,foot+Y*1.57,.409,Dune,11,1,.536);
        rod(foot+Y*1.59,foot+Y*1.59-Z*1.18,.499,Dune,13);
        for(int j=0;j<3;j++){
            orb(foot+Z*.49+X*(j-1)*.218,{.158,.184,.263},Sand,9);
            disc(foot+Y*(.413f+j*.143f),Y,.469,.125,j==1?Lapis:Brass,12);
        }
        V shoulder={side*1.168f,5.231,.014},elbow={side*1.142f,3.891,.611},hand={side*.711f,3.386,1.186};
        orb(shoulder,{.478,.514,.559},Dune,13);
        rod(shoulder,elbow,.413,Dune,11,1,.294);
        rod(elbow,hand,.31,Dune,10,1,.23);
        orb(hand,{.335,.244,.379},Sand,11);
        disc(elbow+Y*.196,Y,.382,.187,Brass,12);
        for(int k=0;k<9;k++){
            float edge=.93f+.277f*k;
            V root=shoulder-Z*.723;
            V tip=root+X*side*edge+Y*(.224*k-1.432)-Z*.742;
            rod(root,tip,.213,k%3?Clay:Lapis,7,.831,.156);
            ball(tip,.189,k%3?Brass:Tile,8);
        }
        for(int k=0;k<5;k++){
            V t={side*(.697f+.147f*k),6.911f,-.152f};
            rod(t,t+X*.256*side-Y*(1.917-.087*k),.212,k%2?Brass:Lapis,8,.98,.178);
        }
    }
    for(int i=0;i<5;i++){
        float w=1.36-i*.115;
        disc(Y*(5.186+.145*i),Y,w,.146,i%2?Lapis:Brass,16);
    }
    V head=Y*6.679;
    orb(head,{1.073,.998,1.177},Sand,19);
    for(float s:signs){
        V eye=head+V{.586f*s,.143f,.902f};
        orb(eye,{.295,.185,.125},Lapis,12);
        orb(eye+Z*.099,{.133,.114,.052},Light,11);
        rod(eye-X*s*.323+Y*.165,eye+X*s*.396+Y*.261-Z*.252,.076,Leather,7);
    }
    rod(head+Z*.92,head+Z*1.451-Y*.102,.301,Copper,12,.93,.221);
    rod(head+Z*1.451-Y*.102,head+Z*1.488-Y*.436,.221,Copper,11,.93,.021);
    disc(head+Y*.931,Y,.811,.218,Lapis,15);
    V disk=head+Y*1.076;
    torus(disk,Z,2.031,.144,Brass,34,7);
    torus(disk,Z,1.872,.072,Light,34,6);
    for(int j=0;j<=14;j++){
        V d=radial(Pi*j/14);
        rod(disk+d*2,disk+d*(j%2?2.327:2.633),.113,Dune,6,1,.016);
    }
}
inline void arcade(){
    // Brass tubes hang at different lengths in the south gallery.
    V c=center(11);
    for(int i=-3;i<=3;i++){
        V q=c+X*i*1.019+Y*(8.54-i*i*.159);
        float length=2.01f+.73f*sinf(i*1.34f);
        V pin=q-Y*.719;
        filament(c+X*i*1.019+Y*(3.87+sqrtf(5.13f*5.13f-i*i*1.019f*1.019f)),pin,.041,Weave);
        rod(pin,pin-Y*length,.178,i%2?Brass:Copper,10);
        for(float h:{.09f,length-.261f})disc(pin-Y*h,Y,.201,.096,Lapis,10);
        lantern(pin-Y*(length+.286),.714);
    }
    meridian::carpet(c+Y*.054,.028,3.23,9.18,Lapis);
    c=center(6);
    meridian::carpet(c+Y*.043,-.156,2.91,7.34,Indigo);
    for(float sign:signs){
        const V p=c+az(sign<0?-2.356f:.741f)*6.965f;
        if(!clearAt(p,.249))continue;
        block(p,.17);
        rod(p,p+Y*4.231,.19,Brick,9,1,.128);
        lantern(p+Y*4.427,1.48);
        for(float h:{.919f,2.715f,3.995f})disc(p+Y*h,Y,.258,.19,Brass,10);
        V a=p+Y*3.816;
        ribbon(a,a+X*sign*1.15,a+X*sign*1.15-Y*2.336,a-Y*2.336,Lapis);
        rod(a,a+X*sign*1.218,.062,Timber,6);
        ribbon(a-Y*2.29,a+X*sign*1.15-Y*2.29,a+X*sign*1.15-Y*2.416,a-Y*2.416,Brass);
    }
}
inline void enrich(){
    seed=35241;
    camp();fruitTree();spillway();inscriptions();pottery();lanternCourt();
    sentinel(4,6.44,-1.31);sentinel(20,6.28,1.531);arcade();
}
}
