#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include<math.h>

#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif

// Physical Constants (SI Units)
#define G 6.67430e-11   // Universal Gravitational Constant (m^3 kg^-1 s^-2)
#define c 299792458.0   // Speed of light in vacuum (m/s)

double current_scale = 5e-5;
double view_range = 1.2;
double ray_density = 0.0025;
#define MAX_RAYS 10000
#define C_SIM 1.0

#define MAX_POINTS 10000

typedef struct {
    GLFWwindow* window;
    int screenWidth;
    int screenHeight;
    float timelineWidth;
    float timelineHeight;
    float aspect;
}Engine;

typedef struct{
    float x,y;
}vec2;

typedef struct{
    vec2 position;
    double mass;
    double r_s;
}BlackHole;

typedef struct{
    double x,y;
    vec2 dir;
    vec2 path[MAX_POINTS];
    int path_count;
    double r,phi,dphi,dr;
    float color_g,color_b,color_r;
}Ray;

Ray rays[MAX_RAYS];
int ray_count=0;

typedef struct{
    double r,phi,dr,dphi;
}State;

State get_State(State s,BlackHole bh){
    State d;
    d.r=s.dr;
    d.phi=s.phi;

    if (s.r<0.01) {
        d.r=0; d.phi=0;
        return d;
    }

    d.dr=((s.r*s.phi*s.phi)-(1.5*bh.r_s*current_scale*s.dphi*s.dphi))*current_scale;
    d.dphi=(-2.0*s.dr*s.dphi/s.r)*current_scale;

    return d;
}

void init_ray(Ray ray){
    if (ray_count<MAX_RAYS) {
        rays[ray_count].x=ray.x;
        rays[ray_count].y=ray.y;
        rays[ray_count].dir.x=ray.dir.x;
        rays[ray_count].dir.y=ray.dir.y;
        rays[ray_count].path_count=0;
        ray_count++;
    }
}

void init_ray_pol(Ray* ray,BlackHole bh){

    double dx=ray->x-bh.position.x;
    double dy=ray->y-bh.position.y;

    ray->r=hypot(dx,dy);
    ray->phi=atan2(dy,dx);
    ray->dr=ray->dir.x*cos(ray->phi)+ray->dir.y*sin(ray->phi);
    ray->dphi=((-ray->dir.x*sin(ray->phi))+ray->dir.y*cos(ray->phi))/ray->r;
}

void geodesic(BlackHole bh,double dt,Ray* ray){
    double d2r=(ray->r*ray->dphi*ray->dphi)-(1.5*bh.r_s*current_scale*ray->dphi*ray->dphi);
    double d2phi =-2.0*ray->dr*ray->dphi/ray->r;
    ray->dr +=d2r*dt;
    ray->dphi +=d2phi*dt;
    ray->r +=ray->dr*dt;
    ray->phi +=ray->dphi*dt;
    
}

void rk4step(Ray* ray,BlackHole bh,double dt){

    State s = {ray->r, ray->phi, ray->dr, ray->dphi};
    State k1=get_State(s,bh);

    State s2 = {s.r+k1.r*dt/2,s.phi+k1.phi*dt/2,s.dr+k1.dr*dt/2,s.dphi+k1.dphi*dt/2};
    State k2 = get_State(s2, bh);

    State s3 = {s.r+k2.r*dt/2, s.phi+k2.phi*dt/2, s.dr+k2.dr*dt/2, s.dphi+k2.dphi*dt/2};
    State k3 = get_State(s3, bh);

    State s4 = {s.r+k3.r*dt, s.phi+k3.phi*dt,s.dr+k3.dr*dt,s.dphi+k3.dphi*dt};
    State k4 = get_State(s4, bh);

    ray->r += (dt/6.0)*(k1.r+2.0*k2.r+2.0*k3.r+k4.r);
    ray->phi +=(dt/6.0)*(k1.phi+2.0*k2.phi+2.0*k3.phi+k4.phi);
    ray->dr +=(dt/6.0)*(k1.dr+2.0*k2.dr+2.0*k3.dr+k4.dr);
    ray->dphi +=(dt/6.0)*(k1.dphi+2.0*k2.dphi+2.0*k3.dphi+k4.dphi);
}

void r_step(BlackHole bh){
    for (int i=0; i<ray_count;i++) {
        if (rays[i].r < bh.r_s*current_scale) continue;

        double dt=0.005;

        geodesic(bh,dt,&rays[i]);

        rays[i].x=bh.position.x+rays[i].r*cos(rays[i].phi);
        rays[i].y=bh.position.y+rays[i].r*sin(rays[i].phi);

        if (rays[i].path_count < MAX_POINTS) {
            rays[i].path[rays[i].path_count].x = (float)rays[i].x;
            rays[i].path[rays[i].path_count].y = (float)rays[i].y;
            rays[i].path_count++;
        }
        
    }
}

void r_rk4step(BlackHole bh){
    for (int i=0; i<ray_count;i++) {

        double adaptive_dt=0.002*(rays[i].r/1.0); 
        if (adaptive_dt<0.0005) adaptive_dt=0.0005;


        if (rays[i].r<bh.r_s*current_scale) continue;


        rk4step(&rays[i], bh, adaptive_dt);
        
        rays[i].x=bh.position.x+rays[i].r*cos(rays[i].phi);
        rays[i].y=bh.position.y+rays[i].r*sin(rays[i].phi);

        if (rays[i].path_count < MAX_POINTS) {
            rays[i].path[rays[i].path_count].x=(float)rays[i].x;
            rays[i].path[rays[i].path_count].y=(float)rays[i].y;
            rays[i].path_count++;
        }
        else {
    for (int j=0;j<MAX_POINTS-1;j++) {
        rays[i].path[j]=rays[i].path[j+1];
    }
    rays[i].path[MAX_POINTS-1].x=(float)rays[i].x;
    rays[i].path[MAX_POINTS-1].y=(float)rays[i].y;
}
        
    }
}

void draw_ray(float aspect) {
    glColor3f(1.0f, 1.0f, 1.0f);
    for (int i=0;i<ray_count;i++) {
            for (int j=0;j< rays[i].path_count;j++) {
                float ratio=(float)j/rays[i].path_count;
                glColor4f(1.0f, 1.0f, 1.0f, ratio);
                glPointSize(1.0f + (ratio*2.0f));
                glBegin(GL_POINTS);
                glVertex2f(rays[i].path[j].x/aspect, rays[i].path[j].y);
                glEnd();
            }
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
        glVertex2f((float)rays[i].x/aspect, (float)rays[i].y);
        glEnd();
    }
}

void draw_rays(BlackHole bh,float aspect) {
    double rs_scaled = bh.r_s * current_scale;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    
    for (int i = 0; i < ray_count; i++) {
        double disk_inner =1.2*rs_scaled;
        double disk_outer = 5.0 * rs_scaled;
        glBegin(GL_LINE_STRIP);
        for (int j = 5; j < rays[i].path_count; j++) {
            float dx=(rays[i].path[j].x-bh.position.x);
            float dy=(rays[i].path[j].y-bh.position.y);
            float pt_r=sqrt(dx*dx+dy*dy);
            float f=(pt_r-rs_scaled)/0.5f; 
            float prev_y = rays[i].path[j-1].y;
            if (rays[i].path[j].x == 0.0f && rays[i].path[j].y == 0.0f) continue;

            if (f<0.1f)f=0.1f;
            if (f>1.0f)f=1.0f;
            float alpha=(float)j/rays[i].path_count;
            glVertex2f(rays[i].path[j].x/aspect, rays[i].path[j].y);

            float dist_to_plane = fabs(rays[i].path[j].y - bh.position.y);
            float disk_thickness = 0.35f; 

            if (dist_to_plane < disk_thickness && pt_r > disk_inner && pt_r < disk_outer) {
                float vertical_fade = 1.0f - (dist_to_plane / disk_thickness);
                vertical_fade = pow(vertical_fade, 12.0f);

                float radial_factor = (pt_r - disk_inner) / (disk_outer - disk_inner);
                float radial_fade = sinf(radial_factor * M_PI);
                float ring_structure = 0.8f + 0.4f * sinf(pt_r * 50.0f); 
                float glow = vertical_fade * radial_fade * alpha * ring_structure;
                glColor4f(1.0f, 0.8f, 0.3f, glow*2.0f); 
                } 
            else {
                glColor4f(0.8f, f*0.8f, f*0.8f, alpha * 0.3f);
                }
            float shadow_edge = 1.01*rs_scaled; 
            float ring_width = 0.15f * rs_scaled;
            float dist_to_shadow = fabs(pt_r - shadow_edge);
            float r = 0.8f; 
            float g = f * 0.8f; 
            float b = f * 0.8f; 
            float a = alpha * 0.3f;            if (dist_to_shadow < ring_width) {
                float ring_intensity = 1.0f - (dist_to_shadow / ring_width);
                
                ring_intensity = pow(ring_intensity, 8.0f); 

                r += ring_intensity * 1.5f; 
                g += ring_intensity * 1.5f;
                b += ring_intensity * 2.0f; 
                a += ring_intensity * 2.0f;
            }

            if (r > 1.0f) r = 1.0f;
            if (g > 1.0f) g = 1.0f;
            if (b > 1.0f) b = 1.0f;
            if (a > 1.0f) a = 1.0f;

            glColor4f(r, g, b, a);
            glVertex2f(rays[i].path[j].x/aspect, rays[i].path[j].y);
        }
        glEnd();
    }
}

void init_bh(BlackHole* bh,vec2 pos,double m){
    bh->position=pos;
    bh->mass=m;   
    bh->r_s=(2.0*G*m/(c*c));
    return;
}

void draw(BlackHole bh,float aspect){
    glColor3f(0.0,0.0,0.0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(bh.position.x/aspect,bh.position.y);
    for (int i=0;i<=100;i++){
        float angle=2.0f*(float)M_PI*i/100;
        float x=(cos(angle)*bh.r_s*current_scale*bh.position.x)/aspect;
        float y=sin(angle)*bh.r_s*current_scale +bh.position.y;
        glVertex2f(x,y);
    }
    glEnd();
}

void reset_rays(BlackHole bh){
    ray_count=0;
    for (double y=-view_range;y<=view_range;y+=ray_density){
        Ray R={
            .x=-1.0,
            .y=y,
            .dir.x=1.0,
            .dir.y=0.0,
            .path_count=0
        };

        if (ray_count<MAX_RAYS) {
            init_ray(R);
            init_ray_pol(&rays[ray_count-1], bh);
        }
    }
}
 
int engine_init(Engine* e){
    if (!glfwInit()) return 0;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_COMPAT_PROFILE);

    e->window=glfwCreateWindow(e->screenWidth,e->screenHeight,"Black Hole Sim",NULL,NULL);
    if(!e->window){
        glfwTerminate();
        return 0;
    }
    glfwMakeContextCurrent(e->window);
    e->aspect=(float)e->screenWidth/(float)e->screenHeight;
    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        printf("Echec Init GLAD\n");
        return 0;
    }
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    return 1;
}

void draw_circle(float x, float y, float radius, float r, float g, float b,float aspect) {
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 100; i++) {
        float theta = 2.0f * 3.1415926f * (float)i / 100.0f;
        float dx = radius * cosf(theta)/aspect;
        float dy = radius * sinf(theta);
        glVertex2f(x + dx, y + dy);
    }
    glEnd();
}

int main(){
    Engine engine = {
        .window = NULL,
        .screenWidth = 1200,
        .screenHeight = 800,
        .timelineWidth = 1e11f,
        .timelineHeight = 7.5e10f
    };

    BlackHole bh;
    vec2 start_pos = {0.0f, 0.0f};
    double current_mass = 1.989e30;
    init_bh(&bh, start_pos, current_mass);

    reset_rays(bh);

    if(!engine_init(&engine)) return -1;

    printf("========================================\n");
    printf("   RELATIVISTIC RAY TRACER CONTROLS     \n");
    printf("========================================\n");
    printf(" [UP / DOWN]   : Increase/Decrease Black Hole Mass\n");
    printf(" [LEFT / RIGHT]: Change Schwarzschild Scale\n");
    printf(" [Z / S]       : Zoom In/Out (Change Ray Density)\n");
    printf("========================================\n");

    while(!glfwWindowShouldClose(engine.window)){

        int changed = 0;

        char title_buffer[256];
        sprintf(title_buffer, 
            "Black Hole Sim | Mass: %.2e kg | Scale: %.2e | Zoom: %.2f | [Arrows]: Mass/Scale [W/S]: Zoom", 
            current_mass, current_scale, view_range);

        glfwSetWindowTitle(engine.window, title_buffer);

        if (glfwGetKey(engine.window, GLFW_KEY_UP) == GLFW_PRESS) {
            current_mass *= 1.02;
            changed = 1;
        }
        if (glfwGetKey(engine.window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            current_mass *= 0.98;
            changed = 1;
        }

        if (glfwGetKey(engine.window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            current_scale *= 1.02;
            changed = 1;
        }
        if (glfwGetKey(engine.window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            current_scale *= 0.98;
            changed = 1;
        }

        if (glfwGetKey(engine.window, GLFW_KEY_W) == GLFW_PRESS) {
            view_range *= 0.98;
            changed = 1;
        }
        if (glfwGetKey(engine.window, GLFW_KEY_S) == GLFW_PRESS) {
            view_range *= 1.02;
            changed = 1;
        }

        if (changed) {

            init_bh(&bh, start_pos, current_mass);
            
            reset_rays(bh); 
        }

        r_rk4step(bh); 

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        draw(bh, engine.aspect);
        draw_rays(bh, engine.aspect);

        glfwSwapBuffers(engine.window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}