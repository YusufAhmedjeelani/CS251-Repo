
#include "shape.h"


using namespace std;

 
 Shape::Shape(){
    x = 0;
    y = 0;

 }//Default Constructor
 
 Shape::Shape(int x, int y){
    this->x = x;
    this->y = y;
 }//Second Constructor with Parameters

 Shape::~Shape(){
 }//Virtual Destructor

 Shape* Shape::copy(){
    return new Shape(this->x, this->y);
 }//Virttual shape copy

int Shape::getX() const{
   return this->x;
}//getx

int Shape::getY() const{
   return this->y;
}//gety

void Shape::setX(int x){
   this->x = x;
}//setx

void Shape::setY(int y){
   this->y = y;
}// sety
string Shape::printShape() const{
   string output;
   output = "It's a Shape at x: " + to_string(getX()) + ", y: " + to_string(getY());
   return output;
   //return "It's a Shape at x: " + to_string(getX()) + ", y: " + to_string(getY());
}

/****CIRCLE CLASS****/

Circle::Circle(){
   radius = 0;
}//Default Constructor

Circle::Circle(int r){
   this->radius = r;
}//Second Constructor with Parameters

Circle::Circle(int x, int y, int r){
   this->x = x;
   this->y = y;
   this->radius = r;
}//Third Constructor with Parameters

Circle::~Circle(){
}//Virutal Destructor

Circle *Circle::copy(){
   return new Circle(this->x, this->y, this->radius);
}//Copy Constructor 

int Circle::getRadius() const{
   return this->radius;
}

void Circle::setRadius(int r){
   this->radius = r;
}

string Circle::printShape() const{
   string output;
   output = "It's a Circle at x: " + to_string(getX()) + ", y: " + to_string(getY()) + ", radius: " + to_string(getRadius());
   return output;
}//Print Function

/****RECTANGLE CLASS****/

Rect::Rect(){
   width = 0;
   height = 0;
}//Default Constructor

Rect::Rect(int w, int h){
   this->width = w;
   this->height = h;
}//Second Constructor with Parameters

Rect::Rect(int x, int y, int w, int h){
   this->x = x;
   this->y = y;
   this->width = w;
   this->height = h;
}//Third Constructor with Parameters

Rect::~Rect(){
}//Destructor

Rect *Rect::copy(){
   return new Rect(this->x, this->y, this->width, this->height);
}//Copy Constructor

int Rect::getWidth() const{
   return this->width;
}

int Rect::getHeight() const{
   return this->height;
}

void Rect::setWidth(int w){
   this->width = w;
}

void Rect::setHeight(int h){
   this->height = h;
}

string Rect::printShape() const{
   string output;
   output = "It's a Rectangle at x: " + to_string(getX()) + ", y: " + to_string(getY()) + " with width: " + to_string(getWidth()) + " and height: " + to_string(getHeight());
   return output;
}//Print Function

/**** RIGHT TRIANGLE *****/

RightTriangle::RightTriangle(){
   base = 0;
   height = 0;
}//Default Constructor

RightTriangle::RightTriangle(int b, int h){
   this->base = b;
   this->height = h;
}//Second Constructor with Parameters

RightTriangle::RightTriangle(int x, int y, int b, int h){
   this->x = x;
   this->y = y;
   this->base = b;
   this->height = h;
}//Third Constructor with Parameters

RightTriangle::~RightTriangle(){
}//Destructor

RightTriangle *RightTriangle::copy(){
   return new RightTriangle(this->x, this->y, this->base, this->height);
}//Copy Constructor

int RightTriangle::getBase() const{
   return this->base;
}

int RightTriangle::getHeight() const{
   return this->height;
}

void RightTriangle::setBase(int b){
   this->base = b;
}

void RightTriangle::setHeight(int h){
   this->height = h;
}

string RightTriangle::printShape() const{
   string output;
   output = "It's a Right Triangle at x: " + to_string(getX()) + ", y: " + to_string(getY()) + " with base: " + to_string(getBase()) + " and height: " + to_string(getHeight());
   return output;
}//Print Function
