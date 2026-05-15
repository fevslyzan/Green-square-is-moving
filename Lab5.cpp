#include "glut.h"
#include "math.h"

double x1_ = -100, y1_ = 200, x2_ = 100, y2_ = 400;  // Координаты квадрата
double x_center = 0, y_center = 300;              // Центр квадрата
double angle = 0;                                  // Угол поворота
double y_offset = 0;                               // Смещение по Y

void drawQuad() {
    glBegin(GL_QUADS);
    glVertex2f(x1_, y1_ + y_offset);
    glVertex2f(x1_, y2_ + y_offset);
    glVertex2f(x2_, y2_ + y_offset);
    glVertex2f(x2_, y1_ + y_offset);
    glEnd();
}

void drawPoint() {
    glPointSize(10);
    glBegin(GL_POINTS);
    glVertex2f(x_center, y_center + y_offset);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glPushMatrix();  

    // Перемещаем центр квадрата в начало координат
    glTranslatef(x_center, y_center + y_offset, 0);
    // Поворачиваем вокруг центра
    glRotatef(angle, 0, 0, 1);
    // Возвращаем обратно
    glTranslatef(-x_center, -(y_center + y_offset), 0);

    glColor3f(0, 1, 0);  
    drawQuad();
    glColor3f(1, 0, 0);  
    drawPoint();

    glPopMatrix();  

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'q') {
        // Движение вниз на 10 пикселей
        y_offset -= 10;

        // Вращение на 15 градусов 
        angle += 15;

        // Перерисовываем
        glutPostRedisplay();
    }
}

void init() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-400, 400, -400, 400);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Green Square with Red Dot");

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    init();
    glutMainLoop();

    return 0;
}
//#include "glut.h"
//#include "math.h"
//
//void drawCenterLine(double x1, double y1, double x2, double y2) {
//	glPointSize(5); //размер точки
//	glColor3f(1, 0, 0.5); //цвет точки
//	glBegin(GL_LINE_STRIP);
//	glVertex2f(x1, y1);
//	glVertex2f(x2, y2);
//	glEnd();
//}
//
////ОТРИСОВКА КВАДРАТА
//void drawQuad(double x1, double y1, double x2, double y2) {
//	glClear(GL_COLOR_BUFFER_BIT);
//	//Рисуем квадрат:
//	glBegin(GL_QUADS);
//	glVertex2f(x1, y1); //левая нижняя вершина
//	glVertex2f(x1, y2); //левая верхняя
//	glVertex2f(x2, y2);  //правая верхняя
//	glVertex2f(x2, y1);  //правая нижняя
//	glEnd();
//}
//
////ОТРИСОВКА ТОЧКИ
//void drawPoint(double x1, double y1) {
//	//Рисуем точку:
//	glPointSize(10); //размер точки
//	glBegin(GL_POINTS);
//	glVertex2i(x1, y1);
//	glEnd();
//}
//
////УДАЛЕНИЕ КВАДРАТА
//void delQuad(double x1, double y1, double x2, double y2, double x_point, double y_point) {
//	//glClear(GL_COLOR_BUFFER_BIT);
//	glColor3d(0, 0, 0);
//	drawQuad(x1, y1, x2, y2);
//}
//
//void drawQuadWithPoint(double x1_, double y1_, double x2_, double y2_, double x_point, double y_point) {
//	glColor3f(0.25, 0.87, 0.81); //цвет квадрата
//	drawQuad(x1_, y1_, x2_, y2_);
//	glColor3f(1, 0, 0.5); //цвет точки
//	drawPoint(x_point, y_point);
//}
//
//void Keyboard(unsigned char key, int a, int b) {
//	static int x1 = -400, y1 = 240, x2 = -240, y2 = 400, x_point = -320, y_point = 320;
//	static int angle = 0;
//	static int sdvig_x = 0;
//	static int sdvig_y = 0;
//	if (key == 'q') {
//
//
//		//Поворот вокруг своего центра:
//		delQuad(x1, y1, x2, y2, x_point, y_point);
//		glTranslatef(x_point, y_point, 0);
//		glRotatef(-2, 0, 0, 1);
//		angle += 2;
//		glTranslatef(-x_point, -y_point, 0);
//		drawQuadWithPoint(x1, y1, x2, y2, x_point, y_point);
//
//		//Опускание вниз:
//		delQuad(x1, y1, x2, y2, x_point, y_point);
//		glRotatef(angle, 0, 0, 1);
//		glTranslated(2, -2.0, 0);
//		sdvig_x += 2;
//		sdvig_y += 2;
//		glRotatef(-angle, 0, 0, 1);
//		drawQuadWithPoint(x1, y1, x2, y2, x_point, y_point);
//
//		//-------------------------------------------------------------
//		glPushMatrix();//Запоминаю матрицу преобразований (когда кубик вращался)
//		glLoadIdentity();//Сбрасываю на единичную
//		gluOrtho2D(-400, 400, -400, 400);//Возвращаю координаты для матрицы
//		drawCenterLine(x_point + sdvig_x, y_point - sdvig_y, x_point, y_point);//Рисую линию
//		glPopMatrix();//Возвращаю матрицу преобразований для дальнейшей работы с кубиком
//			//------------------------------------------------------------
//
//			//-----------------------------------------------------------
//		glutSwapBuffers();
//	}
//
//}
//
//void myDisplay() {
//	glClear(GL_COLOR_BUFFER_BIT);
//	drawQuadWithPoint(-400, 240, -240, 400, -320, 320);
//	//glFlush();
//	glutSwapBuffers();
//
//}
//
//void myInit() {
//	glClearColor(0, 0, 0, 0);
//	glMatrixMode(GL_PROJECTION);
//	glLoadIdentity();
//	gluOrtho2D(-400, 400, -400, 400);
//	glColor3f(1, 0, 0);
//}
//
//void main(int argc, char** argv) {
//	glutInit(&argc, argv); //инициализируем glut
//	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); //устанавливаем режим дисплея
//	glutInitWindowSize(800, 800); //устанавливаем размер окна
//	glutCreateWindow("OpenGL example"); //открываем окно на экране
//	glutDisplayFunc(myDisplay); //регистрируем функции обратного вызова
//	glutKeyboardFunc(Keyboard);
//	myInit();
//	glutMainLoop(); //входим в бесконечный цикл
//}
