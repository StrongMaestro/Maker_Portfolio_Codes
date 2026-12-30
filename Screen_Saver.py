import turtle as ninja
from random import *

# Deklarimi i variablave globale per gjeresine dhe lartesine e dritares
global width, height

def changePenSize(maxSize):
    """ Funksion per te ndryshuar madhesine e lapsit
    :parametri maxSize: Madhesia maksimale """
    ninja.pensize(random()*maxSize)

def generateRandomRGB():
    """ Funksion per te gjeneruar nje ngjyre te rastesishme RGB """
    return (randrange(0,256), randrange(0,256), randrange(0,256))

def contourRandom():
    """ Funksion per te filluar mbushjen me nje ngjyre te rastesishme """
    ninja.fillcolor(generateRandomRGB())
    ninja.begin_fill()

def moveRandom():
    """ Funksion per te levizur Turtle ne nje pozicion te rastesishem ne dritare """
    newPos = (random()*width - width/2, random()*height - height/2)
    ninja.goto(newPos)

def changeColor():
    """ Funksion per te ndryshuar ngjyren e Turtle """
    ninja.color(generateRandomRGB())

# Konfigurimi fillestar i dritares se Turtle
ninja.title("Screen Saver") 
ninja.speed(5)
screen = ninja.Screen()
screen.setup(width = 1.0, height = 1.0)
ninja.colormode(255)
width = ninja.window_width()
height = ninja.window_height()

# Ndryshimi i ngjyres se lapsit dhe i sfondit fillestar
changeColor()
ninja.bgcolor(generateRandomRGB())

# Ulim lapsin per te filluar vizatimin
ninja.pendown()
# Mund te ndryshoni kete variabel te madhesise maksimale
maxsize = 40

# Variabla kontrolli per veprime te ndryshme (per te shmangur perseritjen e te njejtit veprim)
isFillStarted = False
isColorChanged = False
isSizeChanged = False

# Probabilitetet per secilin veprim
chances = {"move": 20, "color": 20, "contour": 5, "size": 15}

# Llogaritja e shanseve te kombinuara per çdo veprim
totalChance = 0
combineChance = chances.copy()
for key in chances.keys():
    totalChance += chances[key]
    combineChance[key] = totalChance

# Degjimi i komandave nga tastiera (P per pauze)
screen.listen()

# Cikli kryesor per te ekzekutuar veprime te rastesishme
while(True):
    # Dalja nga programi me shtypjen e tastes "p"
    screen.onkeypress(ninja.done, key="p")

    # Zgjedhja e nje veprimi bazuar ne probabilitetet
    choice = randrange(0, totalChance + 1)

    # Levizje e rastesishme
    if(choice < combineChance["move"]):
        moveRandom()
        isColorChanged = False
        isSizeChanged = False

    # Ndryshim ngjyre
    elif(choice < combineChance["color"]):
        if(not isColorChanged):
            changeColor()
            isColorChanged = True
        else:
            continue

    # Fillimi i mbushjes me ngjyre te rastesishme
    elif(choice < combineChance["contour"] and not isFillStarted):
        contourRandom()
        isFillStarted = True

    # Perfundimi i mbushjes
    elif(choice < combineChance["contour"]):
        if(isFillStarted):
            ninja.end_fill()
            isFillStarted = False
        else:
            continue

    # Ndryshimi i madhesise se lapsit
    elif(choice < combineChance["size"]):
        if(not isSizeChanged):
            changePenSize(maxsize)
            if(maxsize > 30):
                maxsize = maxsize - randrange(0,21)//7
            isSizeChanged = True
        else:
            continue

         
print(ninja.pos())
ninja.done()