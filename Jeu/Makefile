# Variables ------------------------------------------------------
# compilateur
CC = gcc
# options de compilation
CFLAGS = -Wall -std=c99 -g
INC = -I


# Répertoires
# direction vers les fichiers dans le dossier "include"
DIR_INC = include
# direction vers le fichiers dans le dossier "obj"
DIR_OBJ = obj
# direction vers le fichiers dans le dossier "src"
DIR_SRC = src
# direction vers le fichiers dans le dossier "bin"
DIR_BIN = bin


SRC_FILES = actions_fonctionnement.c actions_principales.c lecture_csv.c interface.c jeu_carcassonne.c 
SRC_TEST_FILES = actions_fonctionnement.c actions_principales.c lecture_csv.c interface.c test.c
INC_FILES = actions_fonctionnement.h actions_principales.h lecture_csv.h interface.h elements_jeu.h
OBJ_FILES = $(patsubst %.c, %.o, $(SRC_FILES))
OBJ_TEST_FILES = $(patsubst %.c, %.o, $(SRC_TEST_FILES))

SRCS = $(wildcard $(DIR_SRC)/*.c)
INCS = $(wildcard $(DIR_INC)/*.h)
OBJS = $(patsubst %.o, $(DIR_OBJ)/%.o, $(OBJ_FILES))
OBJS_TEST = $(patsubst %.o, $(DIR_OBJ)/%.o, $(OBJ_TEST_FILES))


# Ensemble des règles ---------------------------------------------

# make -C ./.. test (from the bin directory)
# make -C ./.. jeu_carcassonne (from the bin directory)

jeu_carcassonne : lecture_csv.o actions_principales.o actions_fonctionnement.o interface.o jeu_carcassonne.o
	@echo "Création de l'exécutable"
	$(CC) $(CFLAGS) -o $(DIR_BIN)/$@ $(OBJS)

test : lecture_csv.o actions_principales.o actions_fonctionnement.o interface.o test.o
	@echo "Création de l'exécutable"
	$(CC) $(CFLAGS) -o $(DIR_BIN)/$@ $(OBJS_TEST)		

lecture_csv.o : $(DIR_SRC)/modele/lecture_csv.c $(INCS)
	@echo "LECTURE_CSV : création du fichier .o"
	$(CC) $(CFLAGS) -I $(DIR_INC) -c $<
	mv ./lecture_csv.o $(DIR_OBJ)/
	@echo " "

interface.o : $(DIR_SRC)/vue/interface.c $(INCS)
	@echo "INTERFACE : création du fichier .o"
	$(CC) $(CFLAGS) -I $(DIR_INC) -c $<
	mv ./interface.o $(DIR_OBJ)/
	@echo " "

actions_principales.o : $(DIR_SRC)/controleur/actions_principales.c $(INCS)
	@echo "ACTIONS_PRINCIPALES : création du fichier .o"
	$(CC) $(CFLAGS) -I $(DIR_INC) -c $<
	mv ./actions_principales.o $(DIR_OBJ)/
	@echo " "

actions_fonctionnement.o : $(DIR_SRC)/controleur/actions_fonctionnement.c $(INCS)
	@echo "ACTIONS_FONCTIONNEMENT : création du fichier .o"
	$(CC) $(CFLAGS) -I $(DIR_INC) -c $<
	mv ./actions_fonctionnement.o $(DIR_OBJ)/
	@echo " "

test.o : $(DIR_SRC)/test/test.c $(INCS)
	@echo "TEST : création du fichier .o"
	$(CC) $(CFLAGS) -I $(DIR_INC) -c $<
	mv ./test.o $(DIR_OBJ)/
	@echo " "

jeu_carcassonne.o : $(DIR_SRC)/jeu_carcassonne.c $(INCS)
	@echo "JEU_CARCASSONNE : création du fichier .o"
	$(CC) $(CFLAGS) -I $(DIR_INC) -c $<
	mv ./jeu_carcassonne.o $(DIR_OBJ)/
	@echo " "


clean:
	rm -f $(DIR_OBJ)/*.o

mrproper: clean
	rm -f $(DIR_BIN)/*.exe