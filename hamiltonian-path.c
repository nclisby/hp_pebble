#include <pebble.h>
#define _SECONDS_

static Window *s_main_window;
static TextLayer *s_time_layer;
static TextLayer *s_date_layer;
static Layer *figure_layer;
static GColor8 fig_colour;
static GColor8 text_colour;

#define _N_ 36
#define _W_ 6
#define _H_ 6
//space
#define _S_ 18
//monomer size
#define _M_ 10

//initial configurations, generated via web app.
static short w0[2*_N_] =
{5,5,4,5,3,5,2,5,1,5,1,4,1,3,2,3,2,4,3,4,3,3,4,3,4,4,5,4,5,3,5,2,4,2,3,2,3,1,4,1,5,1,5,0,4,0,3,0,2,0,1,0,0,0,0,1,1,1,2,1,2,2,1,2,0,2,0,3,0,4,0,5};

static short w1[2*_N_] =
{0,0,1,0,2,0,2,1,2,2,1,2,1,1,0,1,0,2,0,3,0,4,0,5,1,5,2,5,3,5,4,5,5,5,5,4,4,4,3,4,2,4,1,4,1,3,2,3,3,3,3,2,3,1,4,1,4,2,4,3,5,3,5,2,5,1,5,0,4,0,3,0};

static short w2[2*_N_] =
{2,0,3,0,4,0,5,0,5,1,5,2,5,3,4,3,4,4,5,4,5,5,4,5,3,5,3,4,3,3,2,3,2,4,2,5,1,5,0,5,0,4,1,4,1,3,1,2,2,2,3,2,4,2,4,1,3,1,2,1,1,1,1,0,0,0,0,1,0,2,0,3};

static short w3[2*_N_] =
{1,3,1,4,2,4,3,4,4,4,4,3,3,3,2,3,2,2,1,2,0,2,0,1,0,0,1,0,1,1,2,1,2,0,3,0,3,1,3,2,4,2,4,1,4,0,5,0,5,1,5,2,5,3,5,4,5,5,4,5,3,5,2,5,1,5,0,5,0,4,0,3};

static short w4[2*_N_] =
{0,2,0,3,0,4,0,5,1,5,1,4,1,3,1,2,2,2,2,1,1,1,0,1,0,0,1,0,2,0,3,0,4,0,5,0,5,1,4,1,3,1,3,2,4,2,5,2,5,3,5,4,5,5,4,5,4,4,4,3,3,3,3,4,3,5,2,5,2,4,2,3};

static short * w = w0;

static void reverseWalk(int i1, int i2) {
    int j;
    int jlim = (i2-i1+1)/2;
    short temp;
    for (j=0; j<jlim; j++)
    {
        temp = w[2*i1+2*j];
        w[2*i1+2*j] = w[2*i2-2*j];
        w[2*i2-2*j] = temp;
        temp = w[2*i1+2*j+1];
        w[2*i1+2*j+1] = w[2*i2-2*j+1];
        w[2*i2-2*j+1] = temp;
    }
}


static int inSublattice(short x, short y) {
    return ((x >= 0) && (x < _W_) && (y >= 0) && (y < _H_));
} 

static void backbite_right(short xstep, short ystep)
{
    //choose right hand end
    short x, y;
    int j;
    x = w[2*(_N_-1)]+xstep;
    y = w[2*(_N_-1)+1]+ystep;
    //check to see if neighbour is in sublattice
    if (inSublattice(x,y))
    {
        //Now check to see if it's already in path
        int inPath = 0;
        //for (j=n-2; j>=0; j--)
        for (j=_N_-2; j>=0; j-=2)
        {
            if ((x == w[2*j]) && (y == w[2*j+1]))
            {
                inPath = 1;
                break;
            }
        }
        if (inPath)
        {
            reverseWalk(j+1,_N_-1);
        }
    }
}

static void backbite_left(short xstep, short ystep)
{
    //choose right hand end
    short x, y;
    int j;
    x = w[0]+xstep;
    y = w[1]+ystep;
    //check to see if neighbour is in sublattice
    if (inSublattice(x,y))
    {
        //Now check to see if it's already in path
        int inPath = 0;
        //for (j=n-2; j>=0; j--)
        for (j=1; j<_N_; j+=2)
        {
            if ((x == w[2*j]) && (y == w[2*j+1]))
            {
                inPath = 1;
                break;
            }
        }
        if (inPath)
        {
            reverseWalk(0,j-1);
        }
    }
}


static void backbite(int * extra_step)
{
    short xstep = 0;
    short ystep = 0;
    int madeMove = 0;
    //alternate ends
    static int left = 1;
    while (!madeMove) {
        switch (rand() % 4)
        {
            case 0:
                xstep = 1;
                ystep = 0;
                break;
            case 1:
                xstep = -1;
                ystep = 0;
                break;
            case 2:
                xstep = 0;
                ystep = 1;
                break;
            case 3:
                xstep = 0;
                ystep = -1;
                break;
        }
        if (left)
        {
            //check that step remains in sublattice and is not an immediate return
            if ((inSublattice(w[0]+xstep,w[1]+ystep)) && 
                ((w[0] + xstep != w[2]) || (w[1] + ystep != w[3]))) {
                extra_step[0] = w[0]+xstep;
                extra_step[1] = w[1]+ystep;
                backbite_left(xstep,ystep);
                extra_step[2] = w[0];
                extra_step[3] = w[1];
                madeMove = 1;
            }
        }
        else
        {
            //check that step remains in sublattice and is not an immediate return
            if ((inSublattice(w[2*(_N_-1)]+xstep,w[2*(_N_-1)+1]+ystep)) && 
                ((w[2*(_N_-1)] + xstep != w[2*(_N_-2)]) || (w[2*(_N_-1)+1] + ystep != w[2*(_N_-2)+1]))) {
                extra_step[0] = w[2*(_N_-1)]+xstep;
                extra_step[1] = w[2*(_N_-1)+1]+ystep;
                backbite_right(xstep,ystep);
                extra_step[2] = w[2*(_N_-1)];
                extra_step[3] = w[2*(_N_-1)+1];
                madeMove = 1;
            }
        }
    }
    left = !left;

}


static void draw_walk(GContext *ctx) {
    int i;
    static int state = 1;
    static int extra_step[4] = {0,0,0,0};

    if (state) {
        backbite(extra_step);
    }
    if (state) {
        //draw extra step - completes the loop, making algorithm more intelligible
        if (extra_step[0] == extra_step[2]) {
            //vertical step
            if (extra_step[1] < extra_step[3])
            {
                //step down
                graphics_fill_rect(ctx, GRect(extra_step[0]*(_M_+_S_),extra_step[1]*(_M_+_S_)+_M_,_M_,_S_), 0, GCornerNone);   
            } else {
                //step up
                graphics_fill_rect(ctx, GRect(extra_step[0]*(_M_+_S_),extra_step[1]*(_M_+_S_)-_S_,_M_,_S_), 0, GCornerNone);                   
            }
        } else {
            //horizontal step
            if (extra_step[0] < extra_step[2])
            {
                //step right
                graphics_fill_rect(ctx, GRect(extra_step[0]*(_M_+_S_)+_M_,extra_step[1]*(_M_+_S_),_S_,_M_), 0, GCornerNone);   
            } else {
                //step left
                graphics_fill_rect(ctx, GRect(extra_step[0]*(_M_+_S_)-_S_,extra_step[1]*(_M_+_S_),_S_,_M_), 0, GCornerNone);                   
            }
        }

    }
    state = !state;
    for (i=0;i<_N_;i++)
    {
        graphics_fill_rect(ctx, GRect(w[2*i]*(_M_+_S_),w[2*i+1]*(_M_+_S_),_M_,_M_), 0, GCornerNone);   
    }
    for (i=1;i<_N_;i++)
    {
        if (w[2*i-2] == w[2*i]) {
            //vertical step
            if (w[2*i-1] < w[2*i+1])
            {
                //step down
                graphics_fill_rect(ctx, GRect(w[2*i-2]*(_M_+_S_),w[2*i-1]*(_M_+_S_)+_M_,_M_,_S_), 0, GCornerNone);   
            } else {
                //step up
                graphics_fill_rect(ctx, GRect(w[2*i-2]*(_M_+_S_),w[2*i-1]*(_M_+_S_)-_S_,_M_,_S_), 0, GCornerNone);                   
            }
        } else {
            //horizontal step
            if (w[2*i-2] < w[2*i])
            {
                //step right
                graphics_fill_rect(ctx, GRect(w[2*i-2]*(_M_+_S_)+_M_,w[2*i-1]*(_M_+_S_),_S_,_M_), 0, GCornerNone);   
            } else {
                //step left
                graphics_fill_rect(ctx, GRect(w[2*i-2]*(_M_+_S_)-_S_,w[2*i-1]*(_M_+_S_),_S_,_M_), 0, GCornerNone);                   
            }
        }
    }
}   

static void draw_figure(Layer *figure_layer, GContext *ctx) {

    graphics_context_set_fill_color(ctx, fig_colour);

    draw_walk(ctx);
}

static void handle_minute_tick(struct tm* tick_time, TimeUnits units_changed) {
    // Needs to be static because it's used by the system later.
    static char s_time_text[] = "00:00";

    strftime(s_time_text, sizeof(s_time_text), "%T", tick_time);
    text_layer_set_text(s_time_layer, s_time_text);

    static char date_buffer[16];
    //strftime(date_buffer, sizeof(date_buffer), "%a %d %b", tick_time);
    //strftime(date_buffer, sizeof(date_buffer), "%e / %m", tick_time);
    strftime(date_buffer, sizeof(date_buffer), "%a   %e / %m", tick_time);
    text_layer_set_text(s_date_layer, date_buffer);

    //handle_battery(battery_state_service_peek());
}

static void main_window_load(Window *window) {
    Layer *window_layer = window_get_root_layer(window);
    GRect bounds = layer_get_frame(window_layer);

    s_time_layer = text_layer_create(GRect(8, 3, bounds.size.w, 60));
    text_layer_set_text_color(s_time_layer, text_colour);
    text_layer_set_background_color(s_time_layer, GColorClear);
    //text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_GOTHIC_28));
    text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_BITHAM_34_MEDIUM_NUMBERS));
    //text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_BITHAM_42_LIGHT));
    text_layer_set_text_alignment(s_time_layer, GTextAlignmentLeft);

    // Create date TextLayer
    s_date_layer = text_layer_create(GRect(0, bounds.size.h - 30, bounds.size.w-10, 30));
    text_layer_set_text_color(s_date_layer, text_colour);
    text_layer_set_background_color(s_date_layer, GColorClear);
    //text_layer_set_font(s_date_layer, fonts_get_system_font(FONT_KEY_GOTHIC_18));
    text_layer_set_font(s_date_layer, fonts_get_system_font(FONT_KEY_GOTHIC_24));
    text_layer_set_text_alignment(s_date_layer, GTextAlignmentRight);

    // Ensures time is displayed immediately (will break if NULL tick event accessed).
    // (This is why it's a good idea to have a separate routine to do the update itself.)
    time_t now = time(NULL);
    struct tm *current_time = localtime(&now);
#ifdef _SECONDS_
    //handle_second_tick(current_time, SECOND_UNIT);
    handle_minute_tick(current_time, SECOND_UNIT);
    tick_timer_service_subscribe(SECOND_UNIT, handle_minute_tick);
#else
    handle_minute_tick(current_time, MINUTE_UNIT);
    tick_timer_service_subscribe(MINUTE_UNIT, handle_minute_tick);
#endif

    layer_add_child(window_layer, text_layer_get_layer(s_time_layer));
    layer_add_child(window_layer, text_layer_get_layer(s_date_layer));

    //old:
    //144x168
    //6*monomer + 5*space
    //80x80 space?
    //s = 10, m = 6,  86x86
    //new:
    //200x228
    int fig_size = 6*_M_+5*_S_;
    int x_offset = (200-fig_size)/2;

    figure_layer = layer_create(GRect(x_offset, 48, fig_size, fig_size));
    layer_set_update_proc(figure_layer, draw_figure);

    layer_add_child(window_layer, figure_layer);

}

static void main_window_unload(Window *window) {
    tick_timer_service_unsubscribe();
    text_layer_destroy(s_time_layer);
    text_layer_destroy(s_date_layer);
    layer_destroy(figure_layer);
}

static void init() {
    //colours from: https://developer.rebble.io/guides/tools-and-resources/color-picker/
    //64 colour palette available for Emery / Pebble Time 2
    fig_colour = GColorVividCerulean;
    //fig_colour = GColorWhite;
    //text_colour = GColorWhite;
    //text_colour = GColorMintGreen;
    //text_colour = GColorRichBrilliantLavender;
    text_colour = GColorInchworm;
    srand(time(NULL));
    switch(rand() % 5) {
        case 0:
            w = w0;
            break;
        case 1:
            w = w1;
            break;
        case 2:
            w = w2;
            break;
        case 3:
            w = w3;
            break;
        case 4:
            w = w4;
            break;
    }
    int i;
    int extra_step[4];
    for (i=0; i<3; i++) {
        backbite(extra_step);
    }
    s_main_window = window_create();
    window_set_background_color(s_main_window, GColorBlack);
    window_set_window_handlers(s_main_window, (WindowHandlers) {
                               .load = main_window_load,
                               .unload = main_window_unload,
                               });
    window_stack_push(s_main_window, true);
}

static void deinit() {
    window_destroy(s_main_window);
}

int main(void) {
    init();
    app_event_loop();
    deinit();
}
