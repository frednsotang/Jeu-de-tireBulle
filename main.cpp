#include "inc/SDL.h"
#include "inc/SDL_timer.h"
#include  "inc/SDL_image.h"
#include<stdio.h>
#include<stdlib.h>
#include<iostream>
#include<cmath>
#include<algorithm>
#include<vector>
#include<time.h>
#include<chrono>
#include<random>
#include<string>
#define  WIDTH_PLAYER  124 
#define  HEIGHT_PLAYER 64
#define  WIDTH_SHOOT   3
#define  RADIUS_SHOOT  7
#define  SIZE_P        4



#undef main 


using  namespace  std;


struct  balle  
{
     SDL_Rect  ball      =  {650/2,540/2,WIDTH_SHOOT,WIDTH_SHOOT};
     SDL_Color ball_clr;
     bool isAlive        =   true;
     double    vx        =   0; 
     double    vy        =   0; 
};
struct  enny  
{
   SDL_Rect  enny       =  {0,0,10,10};
   SDL_Color enny_clr;
   bool  isAlive        =  true;
   int r                =  0;
  double velocityEnnyX  =  0;
  double velocityEnnyY  =  0;
};
struct  particule 
{
      SDL_Rect  p      =  {0,0,12,12};
      SDL_Color p_color;
      double  vy_p     =  0; 
      double  vx_p     =  0;  
      bool    isCreate =  false;

};

void  drawCircle(int  startX  ,  int endX, int x ,  int y  ,  int w , int  dy  , int  radius ,  int currentY,SDL_Renderer  * r , SDL_Color  clr_ball);


int main(int argv   ,  char ** args) 
{ 
   


      if(SDL_Init(SDL_INIT_VIDEO) <  0)  
      {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",SDL_GetError());
      }else  std::cout<<  "Woauh  c'est magnifique    la bibliotheque   pour creer  ma fenetre est prete  !!!"<<std::endl; 
  
      if(IMG_Init(IMG_INIT_JPG  |  IMG_INIT_PNG)  <  0) 
      {
            SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "erreur %s",SDL_GetError()); 
      }else   std::cout<<   "je pourrais  afficher   enfin  mes  images sur  mon  jeu"<<std::endl;


    SDL_Window  *fenetre          = NULL;  
    SDL_Renderer  *rendu          =  NULL;  
    SDL_Color  window_clr         =  {255,255,255,255};
    SDL_Rect   window_dim         =  {SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,650,540};
    SDL_Surface *surf_icon_window =  NULL;
    SDL_Event  evt; 
    
    // data  of  window  Game  
    
    bool  isRunning               =  true; 
    unsigned int  ellapsed        =  25;
    const char *title             =  "BUBBLE SHOOT";
    const char  *path_icon        =  "./res/bubble.jpg"; 
    
    //      data  of    shooter
    
    SDL_Rect   shooter     =  {window_dim.w/2,window_dim.h/2,WIDTH_PLAYER,HEIGHT_PLAYER};
    SDL_Color  clr_shooter =  {162, 203, 139,255}; 
    int   radius           =  20; 
    int   startX           =  0;  
    int   endX             =  0;  
    int   currentY         =  0;
    
    //  data    of  Health  bar  

    SDL_Rect Health_rect     =  {0,0,95,7};
    SDL_Color  health_color  =  {255, 68, 0,255};

    //  data  of shoot

    int    start_ballX       =   0;
    int    end_ballX         =   0; 
    int    current_ballY     =   0;
    double angle             =   0;
    balle b;
    std::vector<balle>array_ball;

    //  data  of Mouse 

    SDL_Rect Mouse_rect = {0,0,45,45};

    // data  palette color 
   
    SDL_Color  color_p[SIZE_P] =  {{150, 45, 24,255},{25, 245, 17,255},{245, 17, 89,255},{245, 112, 17,255}};
    unsigned  int index   =  0;

    //  enny   data  

    int    radiusEnny    =  0;
    int    currentEnnyY  =  0; 
    int    startEnnyX    =  0; 
    int    endEnnyX      =  0;
    enny  e;
    std::vector<enny>enny_array;

    //   data  time 

    int   generateTimeEnny = 1000;  
    auto lastTime          = std::chrono::high_resolution_clock::now();
    int  gameFrame         = 0;
    int  frameEllapsed     = 7;

    //  data  random  

    std::random_device  rd; 
    std::mt19937  generator(rd());

    //  particule  data  

    std::vector<particule>array_part;
    int  radiusP          =  3;
    int  startXp          =  0; 
    int  endXp            =  0; 
    int  currentYP        =  0;
    particule  par;

   //  data score  
   int  score              =  0;
   std::string  score_text;  


   //  Game  Opening  

    if(SDL_CreateWindowAndRenderer(window_dim.w , window_dim.h , 0,&fenetre,&rendu) <  0)  
    {
          SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",SDL_GetError());
    }else  std::cout<<  "Ma  Jolie fenetre  s'affiche pour un  nouveau  Jeu" <<std::endl;
    
    
    SDL_SetWindowTitle(fenetre,title);
    surf_icon_window      =   IMG_Load(path_icon);
    if(surf_icon_window   ==   NULL) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION,"erreur %s",IMG_GetError());}
    SDL_SetWindowIcon(fenetre,surf_icon_window);  
    SDL_FreeSurface(surf_icon_window); 

    
      Health_rect.x     =  shooter.x -  (Health_rect.w /2);
      Health_rect.y     =  shooter.y - 34;
      srand((unsigned)time(NULL));

    
    
    do{
          //  Handle  Input 
         SDL_PollEvent(&evt);  
         switch(evt.type) 
         {
             case SDL_QUIT: isRunning  =  false; break;
             case  SDL_MOUSEBUTTONDOWN : 
             Mouse_rect.x =  evt.motion.x;
             Mouse_rect.y =  evt.motion.y; 
             index  =   rand()  %  (SIZE_P-1);

             angle        =  std::atan2(Mouse_rect.y -  shooter.y ,  Mouse_rect.x - shooter.x);
             b.vx         =  std::cos(angle); 
             b.vy         =  std::sin(angle);
             b.ball_clr   = color_p[index];
             array_ball.push_back(b);
             break;
         }

         //  update 

          auto  currentTime  =   std::chrono::high_resolution_clock::now();
          auto  ellapsedTime =   std::chrono::duration_cast<std::chrono::milliseconds>(currentTime  -  lastTime).count();

          
          if(ellapsedTime  >=  generateTimeEnny) 
          {   
                  gameFrame++;

                 if(gameFrame   %  frameEllapsed  ==  0) 
                 {
                       std::uniform_int_distribution<int>ennyRadiusgenerate(10,30);
                       radiusEnny =   ennyRadiusgenerate(generator);
                 }

                 e.r =  radiusEnny;
                

               std::uniform_int_distribution<int>ennyXgenerate(0,window_dim.w-10);
               std::uniform_int_distribution<int>ennyYgenerate(0,window_dim.h-10);

              int ennyX          =   ennyXgenerate(generator);
              int ennyY          =   ennyYgenerate(generator);

              int  angleEnny     =  std::atan2( shooter.y-ennyY,shooter.x-ennyX);


              e.velocityEnnyX    =  std::cos(angleEnny);  
              e.velocityEnnyY    =  std::sin(angleEnny);

      

               std::uniform_int_distribution<int>r(0,255);
               std::uniform_int_distribution<int>g(0,255);
               std::uniform_int_distribution<int>b(0,255);
               std::uniform_int_distribution<int>a(0,255);

               e.enny_clr.r  =   r(generator);
               e.enny_clr.g  =   g(generator);
               e.enny_clr.b  =   b(generator);
               e.enny_clr.a  =   a(generator);
               
               e.enny.x  =   ennyX;
               e.enny.y  =   ennyY;

               enny_array.emplace_back(e);

               lastTime   =  currentTime;
          }



         for(enny &e :   enny_array) 
         {
             e.enny.x  += e.velocityEnnyX*2;  
             e.enny.y  += e.velocityEnnyY*2;  
         }


         for(auto  &bulle : array_ball) 
         {
              bulle.ball.x +=  b.vx*10;
              bulle.ball.y +=  b.vy*10; 
              if(bulle.ball.x + RADIUS_SHOOT >=  (window_dim.w-20)   ||  bulle.ball.y  +  RADIUS_SHOOT  >=  (window_dim.h-20))  bulle.isAlive = false;
              else if(bulle.ball.x  <=  20   ||  bulle.ball.y  <=  20)  bulle.isAlive = false;
         }

         //  collision  Detected   


         for(auto  &balle  :  array_ball)  
         {
               for(auto  &enn  :   enny_array) 
               {
                     if(SDL_HasIntersection(&balle.ball,&enn.enny)  &&  enn.isAlive ==  true) 
                     {
                          enn.isAlive      = false;
                          balle.isAlive    = false;

                          if(enn.isAlive ==  false) 
                          {
                                for(int i =  0;  i  < 30;  i++) 
                                {
                                   par.p.x  =  enn.enny.x;  
                                   par.p.y  =  enn.enny.y;

                                   std::uniform_real_distribution<double>particuleX(-3.5,3.5);
                                   std::uniform_real_distribution<double>particuleY(-3.5,3.5);

                                   par.vx_p     =  particuleX(generator);
                                   par.vy_p     =  particuleY(generator);
                                   par.isCreate =  true;

                                   par.p_color  =  {enn.enny_clr.r ,  enn.enny_clr.g , enn.enny_clr.b , enn.enny_clr.a};

                                   array_part.push_back(par);
                                }
                          }

                          score+=1;
                     }
                    
               }
         }


         //  collision  with  player  


         for( auto &enny :  enny_array) 
         {
              if(SDL_HasIntersection(&enny.enny ,&shooter)) 
              {
                  //  Health_rect.w-=0.5;
              }
         }

     
         for(auto &particule :   array_part)  
         {
            particule.p.x +=  particule.vx_p*2;
            particule.p.y +=  particule.vy_p*2;
         }


         //  setScore  


         score_text =  "BUBBLE  SHOOT  ||  score :" +  std::to_string(score);

         SDL_SetWindowTitle(fenetre,score_text.c_str());


       //   Renderclear 
        SDL_SetRenderDrawColor(rendu,window_clr.r,window_clr.g,window_clr.b,window_clr.a);  
        SDL_RenderClear(rendu);


        //  draw  Player   
        
        drawCircle(startX,endX,shooter.x,shooter.y,shooter.w,shooter.h,radius,currentY,rendu,clr_shooter); 

        //  draw  Health  bar 

        SDL_SetRenderDrawColor(rendu,health_color.r,health_color.g,health_color.b,health_color.a);
        SDL_RenderFillRect(rendu,&Health_rect);
        
        //  draw  shoot  

        std::for_each(array_ball.begin()  ,  array_ball.end(),[&](auto  &b) 
        {
              if(b.isAlive) 
              {
                  drawCircle(start_ballX,end_ballX,b.ball.x , b.ball.y,b.ball.w , b.ball.h,RADIUS_SHOOT,current_ballY,rendu,b.ball_clr);
              }
        });

        //  draw  enny

        std::for_each(enny_array.begin() , enny_array.end() , [&](auto  &enny)
        {
           if(enny.isAlive) 
           {
               drawCircle(startEnnyX,endEnnyX,enny.enny.x , enny.enny.y,enny.enny.w,enny.enny.h,enny.r,currentEnnyY,rendu,enny.enny_clr);
           }
        });


        //  draw  particule  

        std::for_each(array_part.begin() ,  array_part.end() , [&](auto  &part) 
        {
             if(part.isCreate ==  true) 
             {     
    
                    drawCircle(startXp,endXp,part.p.x , part.p.y,part.p.w,part.p.h,radiusP,currentYP,rendu,part.p_color);
                    part.isCreate == false;
             }
        });


        //  refresh  window  

        SDL_RenderPresent(rendu);  
        SDL_Delay(ellapsed);

    }while(isRunning   !=  false);
      
     SDL_DestroyRenderer(rendu);  
     SDL_DestroyWindow(fenetre);  

     IMG_Quit();
     SDL_Quit();


    return  1;
}


void   drawCircle(int  startX  ,  int endX, int x ,  int y  ,  int w , int  dy  , int  radius ,  int currentY,SDL_Renderer  * r , SDL_Color  clr_ball) 
{
      for(dy =  -radius  ;  dy <=  radius ;  ++dy) 
      {
        w        =   std::sqrt(radius  *  radius   -  dy*dy) *  2; 
        startX   =  x-w/2; 
        endX     =  startX +  w; 
        currentY =  y +  dy;
        SDL_SetRenderDrawColor(r,clr_ball.r,clr_ball.g,clr_ball.b,clr_ball.a);  
        SDL_RenderDrawLine(r,startX,currentY,endX,currentY);
      }
}  