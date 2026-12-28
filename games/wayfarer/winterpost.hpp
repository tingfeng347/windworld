#pragma once
#include "world.hpp"

namespace winterpost {
// Envelopes have modeled overlap seams and a raised wax seal. Both the frozen
// mail wall and the staffed sorting counter use the same miniature sheets.
inline void letter(V p,float w,int wax){
    float h=w*.61;
    box(p,{w,h,.061},Calico);
    V a=p+Z*.04;
    triFace(a-X*(w*.499)+Y*(h*.491),a+X*(w*.499)+Y*(h*.491),a-Y*(h*.135),Linen);
    for(float sign:signs){
        beam(a-X*(sign*w*.499)-Y*(h*.491),a+Y*(h*.091),.017,Leather);
        beam(a-X*(sign*w*.499)+Y*(h*.491),a-Y*h*.125,.016,Timber);
    }
    disc(a+Z*.018-Y*.033,Z,w*.091,.042,wax,9);
    disc(a+Z*.053-Y*.033,Z,w*.039,.021,Brass,7);
}
inline void pigeonholes(float half,int n,int rows,float h){
    float width=half*2/n;
    box({0,h*rows*.5f,-.21},{2*half,h*rows,.101},Bark,.57);
    for(int j=0;j<=rows;j++)box({0,j*h,0},{2*half+.133f,.079,.51},Timber);
    for(int i=0;i<=n;i++)box({i*width-half,h*rows*.5f,0},{.078,h*rows,.512},Timber);
    for(int j=0;j<rows;j++)for(int i=0;i<n;i++){
        V p=X*((i+.5f)*width-half)+Y*(h*j);
        int count=1+(i*13+j*17)%5;
        if(count==1)continue;
        if(count>3){
            Scope envelope(move(p+Y*(h*.48)+Z*.24)*turn(Z,.087*sinf(i*2+j)));
            letter(O,width*.739,(j+i)%3?Scarlet:Midnight);
        }else for(int l=0;l<=count;l++){
            V r=p+Y*(.089+.074*l)+Z*(.061+cosf(i+l)*.037);
            box(r,{width*(.71f+.03f*l),.06,.382},l%2?Linen:Weave);
            box(r+X*.094+Z*.196,{.041,.056,.019},Scarlet);
        }
        box(p+Z*.266,{.253,.079,.023},Brass);
    }
}
inline V shellPoint(int site,int j,int ring){
    const float a=T*j/48;
    const V d=az(a),c=center(site);
    const float r=sites[site].radius;
    const float crease=.38f*sinf(7*a+ring*.19f)+.19f*cosf(13*a)+.155f*sinf(19*a-ring*.19f);
    const float top=site==19?0.f:1.74f;
    const float radii[]={r+.43f,r+.27f,r+.04f,r-.187f,r*.71f,r*.32f};
    const float y[]={-1.27f,1.26f,3.174f,5.34f,7.31f+top,8.42f+top};
    return c+d*(radii[ring]+crease)+Y*(y[ring]+.34*crease+.331*sinf(5*a));
}
inline void grotto(int id){
    const V c=center(id);
    const float r=sites[id].radius;
    for(int i=0;i<48;i++){
        const float angle=T*(i+.5f)/48;
        V d=az(angle),a=c+d*r;
        bool open=!clearAt(a,.239);
        for(int ring=open?3:0;ring<5;ring++){
            Scope stone({},ring>=3?13:0);
            V l=shellPoint(id,i,ring),t=shellPoint(id,i,ring+1);
            V b=shellPoint(id,i+1,ring),u=shellPoint(id,i+1,ring+1);
            int mat=noise2(i*.72f,ring*2.43f)>.824&&ring>=3?Frost:Glacial;
            triFace(l,b,t,mat,.658+.167*ring);
            triFace(t,b,u,mat,rnd(.73,1.1));
            if(ring>=3){
                ribbon(l+d*.19+Y*.36,t+Y*.34,u+Y*.34,b+d*.19+Y*.36,Snow,rnd(.74,.93));
                if(ring==4)ribbon(t,u,u+Y*.34,t+Y*.34,Ice,.51);
            }
        }
        if(!open){
            V ice=shellPoint(id,i,1)-d*.14;
            block(ice-Y*1.25,.481);
            if(i%3==0){
                V p=ice-Y*1.66-d*.23;
                V tip=p+Y*rnd(2.1,4.6)+d*.43;
                rod(p,tip,rnd(.45,.81),Glacial,6,1,.047);
                orb(p+Y*.26,{.66,.42,.59},Snow,7);
            }
        }
        Scope ceiling({},13);
        if(i%4){
            V x=shellPoint(id,i,4);
            float h=rnd(.76f,id==19?2.25f:3.19f);
            rod(x+Y*.19,x-Y*h,rnd(.113,.438),i%5?Glacial:Ice,6,1,.014);
            if(i%4==1)ball(x-Y*h,.06,Glow,6);
        }
        if(i%3==0){
            V lip=shellPoint(id,i,5);
            rod(lip+Y*.128,lip-Y*rnd(.43,2.3),.123,Ice,5,1,.015);
            if(i%9==0)illuminate(lip-Y*2.42,-7.45);
        }
    }
    for(int i=0;i<4;i++)illuminate(c+az(T*i/4)*(r-.42)+Y*2.41,-3.87);
}
inline void letterWall(){
    V c=center(19);
    Scope room(move(c)*turn(Y,Pi*.5));
    block({0,0,-5.32},1.27);
    for(float side:signs){
        block({1.51f*side,0,-5.12},.653);
        V post=X*side*2.09-Z*5.69;
        rod(post-Y*.27,post+Y*4.54,.159,Bark,8);
        lantern(post+Y*3.76+Z*.37,1.23);
        filament(post+Y*3.76+Z*.37,post+Y*4.35,.043,Brass);
    }
    box({0,.61,-5.43},{4.24,1.16,1.068},Plank);
    for(int j=-3;j<=3;j++)box({j*.59f,.554,-4.873},{.53,1.02,.076},Timber,.77+.09*(j%2));
    box({0,1.231,-5.372},{4.42,.172,1.377},Snow);
    { Scope wall(move({0,1.355,-5.624}));pigeonholes(1.87,5,3,.608); }
    beam({-2.33,4.42,-5.63},{2.33,4.42,-5.63},.268,Timber);
    filament({-1.98,3.41,-5.369},{1.98,3.41,-5.369},.037,Brass);
    for(int i=-2;i<=2;i++){
        Scope paper(move(X*(i*.698)+Y*3.777-Z*5.253)*turn(Z,.16*sinf(2*i+.32)));
        letter(O,.63,i?Scarlet:Light);
    }
    for(int i=0;i<19;i++){
        V p=X*(.23f*i-2.07f)+Y*4.43-Z*5.29;
        rod(p,p-Y*(i%6?.6f*rnd(.27,.87):1.08f),.081,Ice,6,.68,.014);
    }
    { Scope mail(move({-.024,1.405,-4.978})*turn(X,-1.284)*turn(Z,.072));letter(O,1.01,Scarlet); }
    for(int i=0;i<4;i++)box({-1.241f+.056f*i,1.35f+.126f*i,-5.097f},{.65,.121,.515},i%2?Calico:Timber);
    lantern({1.467,1.767,-5.094},1.23);
}
inline void prism(){
    V c=center(22);
    disc(c+Y*.043,Y,5.83,.031,Ice,47,.79);
    Scope localRoom(move(c)*turn(Y,-.276));
    V foot=Z*3.724;
    block(foot,1.62);
    for(int k=0;k<17;k++){
        V d=az(T*k/17);
        float h=rnd(1.03,2.64);
        V a=foot+d*1.04;
        rod(a,a+d*.487+Y*h*.832,.299,Glacial,6,1,.247);
        rod(a+d*.487+Y*h*.832,a+d*.58+Y*h,.247,Ice,6,.73,.014);
    }
    V jewel=foot+Y*3.788;
    for(int j=0;j<7;j++){
        V a=jewel+az(T*j/7)*1.107,b=jewel+az(T*(j+1)/7)*1.107;
        triFace(a,b,jewel+Y*2.2,j%3?Glacial:Crystal,.83);
        triFace(b,a,jewel-Y*2.19,j%2?Ice:Glacial,.91);
        filament(a,jewel+Y*2.2,.037,Ice);
        filament(a,jewel-Y*2.19,.037,Glow);
    }
    for(int i=0;i<3;i++){
        V axis=norm(V{.73f*cosf(i*2.42f),1,.53f*sinf(i*2.42f)});
        Scope band({},spin(jewel,(i%2?-1:1)*(.142+i*.07),Y));
        torus(jewel,axis,1.61+.24*i,.033,i==1?Glow:Brass,32,5);
        V q=axial(X,axis);
        ball(jewel+q*(1.61+.24*i),.118,Light,8);
    }
    for(int k=0;k<21;k++){
        V d=az(k*2.39f);
        V a=foot+d*rnd(.15,1.32)+Y*.073;
        for(int j=0;j<6;j++){
            V b=a+d*rnd(.137,.853)+cross(d,Y)*rnd(-.28,.28);
            if(flat(b)>5.47)break;
            filament(a,b,rnd(.011,.027),j%2?Glow:Ice,.82);
            a=b;
        }
    }
    illuminate(jewel,-6.98);
}
inline void mailroom(){
    Scope hut(move(center(23))*turn(Y,.571));
    const float back=-5.06;
    // Walk into the open gable between a sorting bench and the log stove.
    for(float sign:signs){
        for(int i=0;i<14;i++){
            float h=.176f+i*.316f;
            if(i==0)beam({-3.75,h,back},{3.75,h,back},.346,Bark);
            beam({3.605f*sign,h,back},{3.605f*sign,h,-2.816f},.324,i%2?Plank:Bark);
        }
        for(float z:{back,-2.86f}){
            V a{3.604f*sign,0,z};
            block(a,.424);
            rod(a,a+Y*4.731,.213,Timber,8);
            for(float h:{.37f,3.57f,4.14f})disc(a+Y*h,Y,.254,.121,Brass,8);
        }
        block({sign*3.61f,0,-3.86},.582);
        V p{3.604f*sign,0,-2.89};
        cord(p+Y*1.1,p+Y*3.44,p+Z*1.53+Y*4.03,p+Z*3+Y*4.24,.142,Timber,10,6);
        beam(p+Y*4.42-Z*2.66,p+Y*4.42+Z*3.68,.268,Timber);
        filament(p+Z*3.45+Y*4.32,p+Z*3.45+Y*3.34,.039,Metal);
        lantern(p+Z*3.45+Y*3.13,1.26);
        // Faceted snow piled along the edges and quiet windows at either side.
        for(int i=0;i<6;i++){
            V q{sign*3.82f,.079f,back+i*.46f};
            orb(q,{.58f,.34f,.46f},Snow,7,rnd(.81,1.07));
        }
        V a{sign*2.55f,2.52f,back+.235f};
        box(a,{1.49,2.17,.083},Light,.782);
        for(float y:{-1.11f,0.f,1.11f})box(a+Y*y+Z*.081,{1.64,.116,.187},Ink);
        for(float x:{-.78f,0.f,.78f})box(a+X*x+Z*.081,{.123,2.29,.181},Bark);
        illuminate(a+Z*.62,6.4);
        for(int j=0;j<6;j++)block({sign*(j+.5f)*.598f,0,back},.524);
    }
    for(int j=1;j<14;j++){
        float h=.184f+j*.316f;
        beam({-3.77,h,back},{3.77,h,back},.316,j%2?Plank:Bark);
    }
    box({0,2.12,back+.196f},{3.44,3.44,.328},Bark);
    {Scope slots(move({0,1.296,back+.472f}));pigeonholes(1.55,5,5,.498);}
    for(int j=-6;j<=6;j++){
        box({j*.533f,.032,back*.5f},{.509,.068,5.097},j%3?Timber:Plank,.989);
        if(j%2==0)block({j*.491f,0,-3.813},.67);
    }
    box({0,1.01,-3.86},{6.38,.166,1.348},Timber);
    box({0,.49,-3.981},{5.96,.966,.81},Plank);
    for(int j=-4;j<=4;j++){
        box({j*.63f,.54,-3.555},{.568,.813,.081},Bark);
        disc({j*.63f,.695,-3.49},Z,.047,.118,Brass,7);
        if(j==0||j==4)continue;
        Scope paper(move(X*(j*.631)+Y*1.115-Z*3.72)*turn(X,-1.494)*turn(Z,.27*sinf(1.87*j)));
        letter(O,.49,j%3?Scarlet:Light);
    }
    lantern({-2.762,1.578,-3.811},1.07);
    lantern({2.671,1.642,-3.913},1.37);
    Scope eaves({},13);
    for(float sign:signs){
        V end{4.553f*sign,4.638f,-5.972f},ridge{0,7.39f,-5.972f};
        V length=Z*7.224;
        ribbon(end,ridge,ridge+length,end+length,Bark);
        ribbon(end+Y*.118,ridge+Y*.118,ridge+length+Y*.118,end+length+Y*.118,Snow);
        beam(end+length,ridge+length,.32,Timber);
        beam(end,ridge,.34,Timber);
        beam(end,end+length,.272,Timber);
        for(int i=0;i<9;i++)beam(end+Z*(i*.89),ridge+Z*(i*.89),.194,Timber);
        for(int i=0;i<14;i++){
            V p=mixLinear(end+length,ridge+length,(i+.17f)/14);
            orb(p+Y*.189,{.326,.216,.324},Snow,7);
            rod(p,p-Y*rnd(.25,.96),.067,Ice,5,.815,.009);
            if(i%3==1)lantern(p-Y*.325,.45);
        }
    }
    triFace({-3.62,4.41,back},{3.62,4.41,back},{0,7.32,back},Bark);
    beam({-3.69,4.41,1.07},{3.69,4.41,1.07},.232,Timber);
    box({0,5.24,1.12},{1.75,1.36,.126},Midnight);
    letter({0,5.24,1.224},1.34,Scarlet);
}
inline void build(){
    seed=61201;
    grotto(19);grotto(22);letterWall();prism();mailroom();
}
}
