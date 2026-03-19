# Variables ------------------------------------------------------
# compilateur
CC = gcc
# options de compilation
CFLAGS = -Wall -std=c99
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

_SRC = lecture_csv.c
_INC = lecture_csv.h
_OBJ = lecture_csv.o

SRCS = $(patsubst %, $(DIR_SRC)/%, $(_SRC)) 
INCS = $(patsubst %, $(DIR_INC)/%, $(_INC)) 
OBJS = $(patsubst %, $(DIR_OBJ)/%, $(_OBJ)) 



# Ensemble des règles ---------------------------------------------
lecture_csv : $(OBJS)
	@echo "Création de l'exécutable"
	$(CC) $(CFLAGS) -o $@ $<
	mv ./lecture_csv.exe $(DIR_BIN)/

$(OBJS) : $(SRCS) $(INCS)
	@echo "Création du fichier .o"
	$(CC) $(CFLAGS) $(INC) $(DIR_INC) -c $<
	mv ./lecture_csv.o $(DIR_OBJ)/


pwd :
	@echo "Path of Makefile..."
	@echo $(CURDIR)
	@echo $(SRCS)

clean:
	rm -f $(DIR_OBJ)/*.o

mrproper: clean
	rm -f $(DIR_BIN)/*.exe