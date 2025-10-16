/**
 * Hello World Example
 * Created With Genesis-Code extension for Visual Studio Code
 * Use "Genesis Code: Compile" command to compile this program.
 **/
#include <genesis.h>
#include <recursos.h>
//#include <stdio.h>

void movLaserHor(int *, int);
void movLaserVer(int *, int);
void readInput(int *, int *, Sprite *, bool *, bool *, bool *);
bool valPosPerso(int, int);
void corrigePerPos(int *, int *);
void saltaPerso(Sprite *, bool *, int *, int *, int *);
void checkColisiones( int *, int *, int *, int *, int *, int *, bool *, bool *, bool *, int *, int *, int *, int *, int *);
bool checkColisionMonedas(int *, int *, int *, int *, bool *);
bool checkColMonedasBarras(int *, int *, int *, int *, int *, int *);
bool zonaSegura(int *, int *, int *, int *, int *, int *, int *, int *);
void muestraPuntos(int, int);
void pausa();
void gameOver(bool *);
void muestraRandom();
void muestraTiempo();
u16 devuelveSegundos();
void generaCoordenadas();
void desapareceMoneda(Sprite *, int *, int *, int *);
void controlMonedas(int *, int *, int *, int *, int *, int *, bool *, int *);
void muestraFPS();
void panJuego();
int panPrincipal();
int panInstrucciones();

int main()
{
    SYS_disableInts();
    int menuOpc = 0;
    VDP_setScreenWidth320();  
    SYS_enableInts(); 
    while(1)
    {
        switch(menuOpc)
        {
            case 0:
                menuOpc = panPrincipal();
                break;
            case 1:
                panJuego();
                break;
            case 2:
                menuOpc = panInstrucciones();
                break;
        }
        
        SYS_doVBlankProcess();
    }
    return (0);
}

void readInput(int * pe_x, int * pe_y, Sprite * pe, bool * saltando, bool * jugando, bool * terminado)
{
    int inputValue = JOY_readJoypad(JOY_1);
    static bool puedeSaltar = true;
    static bool puedePausar = false;
    static int direccion = 0;//0 nada, 1 izquierda, 2 derecha, 3 arriba, 4 abajo, 5 izq-arr, 6 izq-aba, 7 der-arr, 8 der-aba

    if((inputValue & BUTTON_B))
    {   
        VDP_drawText(" ", 35, 23);  
    }

    if(!*terminado)
    {
        if((inputValue & BUTTON_START))
        {   //LA PAUSA ESTA MEDIA RARA, PAUSANDO AL PERDER SE PUEDE CONTINUAR...
            if(puedePausar)
            {
                *jugando = !*jugando;
                puedePausar = false;
                if(!*jugando) pausa();
                else VDP_drawText("     ", 35, 24);
            }
        }
        else
        {
            puedePausar = true;
        }
    }

    if((inputValue & BUTTON_X))
    {   
        SYS_hardReset();
    }

    if(*jugando) 
    {
        if(!*saltando)
        {
            direccion = 0;
            if(inputValue & BUTTON_UP) 
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    direccion = 3;
                    (*pe_y)--;
                }
            if(inputValue & BUTTON_DOWN)
                if(valPosPerso(*pe_x, *pe_y))
                {
                    direccion = 4;
                    (*pe_y)++;
                }
            if(inputValue & BUTTON_LEFT)
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    direccion = 1;
                    (*pe_x)--;
                }
            if(inputValue & BUTTON_RIGHT) 
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    direccion = 2;
                    (*pe_x)++;
                }

            //DIAGONALES
            //5 izq-arr
            if((inputValue & BUTTON_UP) && (inputValue & BUTTON_LEFT)) 
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    direccion = 5;
                }
            //6 izq-aba,
            if((inputValue & BUTTON_DOWN) && (inputValue & BUTTON_LEFT)) 
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    direccion = 6;
                }
            //7 der-arr
            if((inputValue & BUTTON_UP) && (inputValue & BUTTON_RIGHT)) 
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    direccion = 7;
                }
            //8 der-aba
            if((inputValue & BUTTON_DOWN) && (inputValue & BUTTON_RIGHT)) 
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    direccion = 8;      
                }
        }   

        if((inputValue & BUTTON_A) && puedeSaltar)
        {
            *saltando = true;  
            puedeSaltar = false;
        }

        if(*saltando) saltaPerso(pe, saltando, &direccion, pe_x, pe_y);
    
        if(!(inputValue & BUTTON_A) && !puedeSaltar && !*saltando) 
        {
            puedeSaltar = true;
            SPR_setAnim(pe, 0);//NUNCA ENTRO ACA
            SPR_setDepth(pe, 3);
        }
    }
}

void movLaserHor(int * y, int v)
{
    static bool direccion = false;

    if(!direccion & (*y < 184)) *y += v;
    else direccion = true;

    if(direccion & (*y > 0)) *y -= v;
    else direccion = false;
    
}

void movLaserVer(int * x, int v)
{
    static bool direccion = false;

    if(!direccion & (*x < 208)) *x += v;
    else direccion = true;

    if(direccion & (*x > 0)) *x -= v;
    else direccion = false;
    
}

bool valPosPerso(int x, int y)
{
    return ((x < 232) & (y < 208)) & ((x > 0) & (y > 0));

}

void saltaPerso(Sprite * person, bool * saltando, int * direccion, int * pe_x, int * pe_y)
{
   
    static int conteo = 1;
    int velocidadSalto = 3;//7;
    int duracionSalto = 15;//18;//15;//5;
    
    if( conteo == duracionSalto)
    {
        *saltando = false;
        conteo = 1;
    }

    if(!*saltando)
    {
        SPR_setAnim(person, 0);
        SPR_setDepth(person, 3);
    } 
    else 
    {
        SPR_setAnim(person, 1);
        SPR_setDepth(person, 0);
    }

    if(saltando)
    {
        conteo++;
        switch(*direccion)
        {
            case 1:
                if(valPosPerso(*pe_x, *pe_y)) (*pe_x) -= velocidadSalto;//modificar valPosPerso segun me muevo de a 1 o de mas
                
                break;
            case 2:
                if(valPosPerso(*pe_x, *pe_y)) (*pe_x) += velocidadSalto;//modificar valPosPerso segun me muevo de a 1 o de mas
                
                break;
            case 3:
                if(valPosPerso(*pe_x, *pe_y)) (*pe_y) -= velocidadSalto;//modificar valPosPerso segun me muevo de a 1 o de mas
                
                break;
            case 4:
                if(valPosPerso(*pe_x, *pe_y)) (*pe_y) += velocidadSalto;//modificar valPosPerso segun me muevo de a 1 o de mas
                
                break;
            //5 izq-arr, 6 izq-aba, 7 der-arr, 8 der-aba
            case 5:
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    (*pe_x) -= velocidadSalto;
                    (*pe_y) -= velocidadSalto;
                }
                break;
            case 6:
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    (*pe_x) -= velocidadSalto;
                    (*pe_y) += velocidadSalto;
                }
                break;
            case 7:
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    (*pe_x) += velocidadSalto;
                    (*pe_y) -= velocidadSalto;
                }
                break;
            case 8:
                if(valPosPerso(*pe_x, *pe_y)) 
                {
                    (*pe_x) += velocidadSalto;
                    (*pe_y) += velocidadSalto;
                }
                break;
            default:
                break;
        }
    }
}

void corrigePerPos(int * x, int * y)
{
    //VER TEMA no coincide bien con la barras
    if(*x <= 0) *x = 1;
    if(*y <= 0) *y = 1;
    if(*x >= 232) *x = 231;
    if(*y >= 208) *y = 207;
}

void checkColisiones( int * pe_x, int * pe_y, int * lh_x, int * lh_y, int * lv_x, int * lv_y, bool * saltando, bool * jugando, bool * terminado, int * mo_x, int * mo_y, int * lh_v, int * lv_v, int * ptos)
{
    static bool enColision = false;//PARA QUE EL SALTO SUME PUNTOS UNA SOLA VEZ

    if ((*pe_x + 6 <= *lh_x + 248) &&
        (*pe_x + 18 >= *lh_x) &&
        (*pe_y + 6 <= *lh_y + 35) &&
        (*pe_y + 18 >= *lh_y + 5))
    {
        if(!*saltando)
        {
            gameOver(terminado);
            *jugando = false;
        }
        else
        {
            KLog_U1("saltando lh", 0);
            if(!enColision)
            {
                (*ptos)++;
                enColision = true;
            }
        }
        
        KLog_U1("COLISION HORIZONTAL", 0);
    }


    if ((*pe_x + 6 <= *lv_x + 35) &&
        (*pe_x + 18 >= *lv_x + 5) &&
        (*pe_y + 6 <= *lv_y + 248) &&
        (*pe_y + 18 >= *lv_y))
    {
        if(!*saltando)
        {
            gameOver(terminado);
            *jugando = false;
        }
        else
        {
            KLog_U1("saltando lv", 0);
            if(!enColision)
            {
                (*ptos)++;
                enColision = true;
            }
        }
        KLog_U1("COLISION VERTICAL", 0);
    }

    if(!((*pe_x + 6 <= *lh_x + 248) &&
        (*pe_x + 18 >= *lh_x) &&
        (*pe_y + 6 <= *lh_y + 35) &&
        (*pe_y + 18 >= *lh_y + 5)) &&
        !((*pe_x + 6 <= *lv_x + 35) &&
        (*pe_x + 18 >= *lv_x + 5) &&
        (*pe_y + 6 <= *lv_y + 248) &&
        (*pe_y + 18 >= *lv_y)))
        enColision = false;
}

bool checkColisionMonedas(int * pe_x, int * pe_y, int * mo_x, int * mo_y, bool * saltando)
{
    static bool colisionMoneda = false;

    if ((*mo_x + 6 <= *pe_x + 18) &&
        (*mo_x + 18 >= *pe_x + 6) &&
        (*mo_y + 4 <= *pe_y + 18) &&
        (*mo_y + 20 >= *pe_y + 6) && 
        !*saltando &&
        !colisionMoneda)
    {
        colisionMoneda = true;
        return true;
    }
    if(!((*mo_x + 6 <= *pe_x + 18) &&
        (*mo_x + 18 >= *pe_x + 6) &&
        (*mo_y + 4 <= *pe_y + 18) &&
        (*mo_y + 20 >= *pe_y + 6) && 
        !*saltando))
    {
        colisionMoneda = false;
    }
    return false;
}

bool checkColMonedasBarras(int * lh_x, int * lh_y, int * lv_x, int * lv_y, int * mo_x, int * mo_y)
{
    //VER TEMA CORREGIR LA COLLISIONBOX  YA QUE ASI COMO ESTA ES LA MISMA QUE LA DEL PERSONAJE.
    if ((*mo_x + 6 <= *lh_x + 248) &&
        (*mo_x + 18 >= *lh_x) &&
        (*mo_y + 6 <= *lh_y + 35) &&
        (*mo_y + 18 >= *lh_y + 5))
    {
       return true;
    }


    if ((*mo_x + 6 <= *lv_x + 35) &&
        (*mo_x + 18 >= *lv_x + 5) &&
        (*mo_y + 6 <= *lv_y + 248) &&
        (*mo_y + 18 >= *lv_y))
    {
        return true;
    }
    return false;
}

bool zonaSegura(int * pe_x, int * pe_y, int * lh_x, int * lh_y, int * lv_x, int * lv_y, int * mo_x, int * mo_y)
{
    if(checkColMonedasBarras(lh_x, lh_y, lv_x, lv_y, mo_x, mo_y)) return false;

    if ((*pe_x + 6 <= *mo_x + 18) &&
        (*pe_x + 18 >= *mo_x + 6) &&
        (*pe_y + 6 <= *mo_y + 18) &&
        (*pe_y + 18 >= *mo_y + 6))
    {
        return false;
    }

    return true;
}

void muestraPuntos(int ptos, int mones)
{
    char str_buffer[16];//, mon_buffer[16];
    VDP_drawText("MONEDAS", 32, 0);
    VDP_drawText("SALTOS", 32, 2);
    sprintf(str_buffer, "M%07d", mones);
    VDP_drawText(str_buffer, 32, 1);

    sprintf(str_buffer, "S%07d", ptos);
    VDP_drawText(str_buffer, 32, 3);
}

void pausa()
{
    VDP_drawText("PAUSA", 35, 24);

}

void gameOver(bool * terminado)
{
    *terminado = true;
    VDP_drawText("GAME", 35, 24);
    VDP_drawText("OVER", 35, 25);
}

void muestraFPS()
{
    u32 fps = SYS_getFPS();
    char texto[12];
    sprintf(texto, "F%06lu!", fps);
    VDP_drawText(texto, 32, 15);
}

u16 devuelveSegundos()
{
    u32 tiempo = getTime(1);
    return divu(tiempo, 256);
}

void muestraTiempo()
{   //u32 getTime(u16 fromTick)	
    static bool arranco = true;
    static u16 inicio;
    char t[20];

    if(arranco)
    {
        arranco = false;
        inicio = devuelveSegundos();
    }

    u16 segundos = devuelveSegundos() - inicio;
    sprintf(t, "T%07u", segundos);
    VDP_drawText("TIEMPO", 32, 4);
    VDP_drawText(t, 32, 5);
    
}

void generaCoordenadas(u16 * r, u16 * x, u16 * y)
{
    *r = random();
    *x = *r & 0x00FF; //0x7f = 0b01111111
    *y = ror16(*r, 6) & 0x00FF;

    //si mayor que 224 queda en 224
    if(*x > 229) *x = 229;//245 maximo ancho pantalla
    if(*y > 207) *y = 207;//223 maximo alto pantalla
}

void desapareceMoneda(Sprite * moneda, int * cantidad, int * co_x, int * co_y)
{
    SPR_releaseSprite(moneda);
    (*cantidad)--;
    *co_x = -1;
    *co_y = -1;
}

void controlMonedas(int * pe_x, int * pe_y, int * lh_x, int * lh_y, int * lv_x, int * lv_y, bool * saltando, int * juntadas)
{
    static int cantidad = 0;//maximo 4 monedas en pantalla
    static int coordenadas[8] = { -1, -1, -1, -1, -1, -1, -1, -1};//para colisiones//INDICES: {0, 1, 2, 3, 4, 5, 6, 7} => 0, 2, 4, 6
    u16 r, x, y;

    static Sprite * monedas[4];//INDICES: 0, 1, 2, 3
    //Sprite * mon4 = SPR_addSprite(&moneda, mo_x + 218, mo_y + 194, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    //PAL_setPalette(PAL2, moneda.palette->data, DMA);//puedo usar paleta para cambiar el color cuando va a desaparecer
    int i = 0;
    if( coordenadas[i + i] == -1)
    {
        do{
            generaCoordenadas(&r, &x, &y);
        }while(!zonaSegura(pe_x, pe_y, lh_x, lh_y, lv_x, lv_y, &x, &y));//para que no aparezca debajo de las barras (VER TEMA definir zona seguras)
        
        coordenadas[i + i] = x;
        coordenadas[i + i + 1] = y;

        monedas[i] = SPR_addSprite(&moneda, coordenadas[i + i], coordenadas[i + i + 1], TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
        //PAL_setPalette(PAL3, laser_h.palette->data, DMA);//puedo usar paleta para cambiar el color cuando va a desaparecer
        cantidad++;
    }

    if( coordenadas[i + i] != -1)
    {
        //chequea colision personaje con moneda
        if(checkColisionMonedas(pe_x, pe_y, &coordenadas[i + i], &coordenadas[i + i + 1], saltando))
        {
            desapareceMoneda(monedas[i], &cantidad, &coordenadas[i + i], &coordenadas[i + i + 1]);
            (*juntadas)++;
            
        }
        //chequea colision barra con moneda
        if(checkColMonedasBarras(lh_x, lh_y, lv_x, lv_y, &coordenadas[i + i], &coordenadas[i + i + 1]))
        {
            desapareceMoneda(monedas[i], &cantidad, &coordenadas[i + i], &coordenadas[i + i + 1]);
        }
    }
}

void panJuego()
{
    SYS_disableInts();
    int lh_x = 0;
    int lh_y = 32;

    int lv_x = 32;
    int lv_y = 0;

    int pe_x = 1;
    int pe_y = 1;

    int mo_x = 6;
    int mo_y = 6;
    int lh_v = 1;
    int lv_v = 1;

    bool saltando = false;
    bool jugando = true;
    bool terminado = false;

    int saltos = 0;
    int monedas = 0;

    

    SPR_init();
    

    Sprite * lh1 = SPR_addSprite(&laser_h, lh_x, lh_y, TILE_ATTR(PAL1, TRUE, FALSE, FALSE));

    Sprite * lv1 = SPR_addSprite(&laser_v, lv_x, lv_y, TILE_ATTR(PAL1, TRUE, FALSE, FALSE));

    Sprite * per = SPR_addSprite(&perso, pe_x, pe_y, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));

    //Sprite * mon1 = SPR_addSprite(&moneda, mo_x, mo_y, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    //Sprite * mon2 = SPR_addSprite(&moneda, mo_x, mo_y + 194, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    //Sprite * mon3 = SPR_addSprite(&moneda, mo_x + 218, mo_y, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));
    //Sprite * mon4 = SPR_addSprite(&moneda, mo_x + 218, mo_y + 194, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));//MONEDA AMARILLA QUE LA TOCAS Y AUMENTA VELOCIDAD DE LAS BARRAS

    Sprite * pun = SPR_addSprite(&punto, 246, 222, TILE_ATTR(PAL2, TRUE, FALSE, FALSE));

    //SPR_setDepth(mon1, 4);
    //SPR_setDepth(mon2, 4);
    //SPR_setDepth(mon3, 4);
    //SPR_setDepth(mon4, 4);//MONEDA AMARILLA QUE LA TOCAS Y AUMENTA VELOCIDAD DE LAS BARRAS

    SPR_setDepth(per, 3);
    SPR_setDepth(lh1, 2);
    SPR_setDepth(lv1, 1);

    SPR_setAnim(per, 0);

    PAL_setPalette(PAL1, laser_h.palette->data, DMA);
    PAL_setPalette(PAL2, punto.palette->data, DMA);
    
    

    //muestraRandom();
    SYS_enableInts();
    
    
    while(1)
    {
        /*
        KLog_U1("depth perso: ", (*per).depth);
        KLog_U1("depth lh: ", (*lh1).depth);
        KLog_U1("depth lv: ", (*lv1).depth);
        */
        muestraFPS();
        readInput(&pe_x, &pe_y, per, &saltando, &jugando, &terminado);
        
        if(jugando) muestraTiempo();
        if(jugando) controlMonedas(&pe_x, &pe_y, &lh_x, &lh_y, &lv_x, &lv_y, &saltando, &monedas);

        if(jugando) movLaserHor(&lh_y, lh_v);
        if(jugando) movLaserVer(&lv_x, lv_v);

        if(jugando) checkColisiones(&pe_x, &pe_y, &lh_x, &lh_y, &lv_x, &lv_y, &saltando, &jugando, &terminado, &mo_x, &mo_y, &lh_v, &lv_v, &saltos);

        if(jugando) corrigePerPos(&pe_x, &pe_y);

        if(jugando) muestraPuntos(saltos, monedas);
        SPR_setPosition(per, pe_x, pe_y);
        SPR_setPosition(lh1, lh_x, lh_y);
        SPR_setPosition(lv1, lv_x, lv_y);

        

        SPR_update();
        //For versions prior to SGDK 1.60 use VDP_waitVSync instead.
        SYS_doVBlankProcess();
    }
}

int panInstrucciones()
{
    SYS_disableInts();
    VDP_drawText("HAY QUE SALTAR Y JUNTAR COSAS.", 5, 13);
    VDP_drawText("NO ES MUY COMPLEJO REALMENTE.", 5, 14);
    VDP_drawText("BESOS, Lautaro.", 5, 16);
    
    SYS_enableInts();
    while(1)
    {
        int inputValue = JOY_readJoypad(JOY_1);
        
        if((inputValue & BUTTON_A))
        { 
            VDP_clearTextArea(0, 0, 320, 224);
            return 0;
        }
        SYS_doVBlankProcess();
    }
}

int panPrincipal()
{
    SYS_disableInts();
    char flecha[2] = {127, 0};//CODIGO ASCII DE LA FLECHA HACIA LA DERECHA
    VDP_drawText("EMPEZAR", 15, 13);
    VDP_drawText("INSTRUCCIONES", 15, 14);
    int opc = 1;
    VDP_drawText(flecha, 14, 13);
    SYS_enableInts();
    while(1)
    {
        int inputValue = JOY_readJoypad(JOY_1);
        if((inputValue & BUTTON_UP))
        {   
            opc = 1;
            VDP_drawText(" ", 14, 13);
            VDP_drawText(" ", 14, 14);
            VDP_drawText(flecha, 14, 13);
        }
        if((inputValue & BUTTON_DOWN))
        {   
            opc = 2;
            VDP_drawText(" ", 14, 13);
            VDP_drawText(" ", 14, 14);
            VDP_drawText(flecha, 14, 14);
        }

        if((inputValue & BUTTON_START))
        { 
            VDP_clearTextArea(0, 0, 320, 224);
            return opc;
        }
        SYS_doVBlankProcess();
    }
}