#include <SFML/Graphics.hpp>
#include <iostream>
#include <cstdlib>
#include <vector>
#include <cmath>
//Declarar variaveis globais.
int mouseVector_X1;
int mouseVector_Y1;
int mouseVector_X2;
int mouseVector_Y2;

class objeto {
private:
    //Define as variaveis do objeto, como velocidade, massa e nome.
    int name;
    sf::CircleShape object;
    sf::Vector2f inicial_memory;
public:
    //Acrescenta os valores as variaveis e coloca as funções dos objetos, como renderizar, atualizar e etc.
    sf::Vector2f VectorObject;
    float mass;
    objeto(int id, float Massa, sf::Vector2f VectorInicial) {
        name = id;
        mass = Massa;
        inicial_memory = VectorInicial;
        object.setFillColor(sf::Color::White);
        object.setRadius(Massa);
    }
    void render(sf::RenderWindow& window) {
        //Renderiza
        window.draw(object);
    }
    void set_to_mouse(sf::Vector2i& MouseP) {
        //Seta a posição do objeto para a do Mouse.
        VectorObject.x = MouseP.x;
        VectorObject.y = MouseP.y;
    }
    void process_tick(sf::Vector2f& VectorInicial) {
        VectorObject.x += inicial_memory.x;
        VectorObject.y += inicial_memory.y;
        object.setPosition(VectorObject);
    }
    void inicial_velocity(sf::Vector2i& VectorInicial) {
        VectorObject.y += VectorInicial.y;
        VectorObject.x += VectorInicial.x;
    }
    void vectorAplyGravity(sf::Vector2f& force) {
        inicial_memory.x += force.x;
        inicial_memory.y += force.y;
    }
};

std::vector<objeto> objetos;
int id;

int main()
{
    sf::RenderWindow window(sf::VideoMode(1240, 720), "Gravidade");
    window.setFramerateLimit(60);
    sf::CircleShape shape(70.f);
    shape.setFillColor(sf::Color::Green);
    sf::Vector2f VectorInicial;
    while (window.isOpen())
    {
        sf::Vector2i MouseP = sf::Mouse::getPosition(window);
        sf::Event event;
        while (window.pollEvent(event))
        {
            //Loop de eventos principal.
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Right) {
                    //Define a Posiçãio inicial do mouse assim que o botão inicial do mouse é clicado.
                    id += 1;
                    mouseVector_X1 = MouseP.x;
                    mouseVector_Y1 = MouseP.y;
                }
            }
            if (event.type == sf::Event::MouseButtonReleased) {
                if (event.mouseButton.button == sf::Mouse::Right) {
                    //Definir a velocidade inicial do objeto a ser materializado.
                    mouseVector_X2 = MouseP.x;
                    mouseVector_Y2 = MouseP.y;
                    VectorInicial.x = mouseVector_X2 - mouseVector_X1;
                    VectorInicial.y = mouseVector_Y2 - mouseVector_Y1;
                    std::cout << VectorInicial.x << "  " << VectorInicial.y << std::endl;
                    //Cuidado para não clicar demais e criar tantos objetos ao ponto de encher a memória ram.
                    objeto novo(id, 20, VectorInicial);
                    novo.set_to_mouse(MouseP);
                    objetos.push_back(novo);
                }
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::C)) {
                system("cls");
                std::cout << "terminal limpo" << std::endl;
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::X) {
                if (objetos.size() >= 10) {
                    for (int i = 0; i < 10; i++) {
                        std::cout << objetos.size();
                        std::cout << "10 objetos removidos" << std::endl;
                        objetos.pop_back();
                    }
                }
            }
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
        //As atualizações dos objetos, gravidade e do display
        for (objeto& objg : objetos) {
            sf::Vector2f force;
            float distance;
            float F, Fx, Fy;
            for (objeto& objx : objetos) {
                if (&objx == &objg) {}
                else {
                    float deltaX = objx.VectorObject.x - objg.VectorObject.x;
                    float deltaY = objx.VectorObject.y - objg.VectorObject.y;
                    distance = sqrt(std::pow(deltaX, 2) + std::pow(deltaY, 2));
                    F = 6.68 * (objg.mass * objx.mass)  / std::pow(distance, 2);
                    Fx = F * (deltaX / distance);
                    Fy = F * (deltaY / distance);
                    force.x = Fx;
                    force.y = Fy;
                    objg.vectorAplyGravity(force);
                }
            }
        }
        window.clear();
        for (objeto& obj : objetos) {
            obj.process_tick(VectorInicial);
            obj.render(window);
        }
        window.display();
    }
    return 0;
}