###############################################
# Makefile simple: lexer + parser (Bison)     #
###############################################

# Compilateur & outils
CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2 -Iinclude
BISON  = bison

# Dossiers
SRC_DIR = src
INC_DIR = include
BUILD_DIR = build

# Sources communes
HEADERS      = $(INC_DIR)/lexer.h $(INC_DIR)/symbols.h $(INC_DIR)/ast.h $(INC_DIR)/ast_to_dot.h
COMMON_OBJS  = $(BUILD_DIR)/lexer.o $(BUILD_DIR)/symbols.o $(BUILD_DIR)/ast.o $(BUILD_DIR)/ast_to_dot.o

# Binaire lexer (affiche les tokens)
LEXER_BIN    = lexer
LEXER_OBJS   = $(BUILD_DIR)/lexer_main.o $(COMMON_OBJS)

# Binaire parser (Bison)
PARSER_BIN   = parser
PARSER_OBJS  = $(BUILD_DIR)/parser.tab.o $(BUILD_DIR)/yylex_adapter.o $(BUILD_DIR)/parse_main.o $(COMMON_OBJS)

# Règle par défaut: construire le lexer (parser sur demande)
all: $(BUILD_DIR) $(LEXER_BIN) $(PARSER_BIN)

###############################################
# Build
###############################################

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(LEXER_BIN): $(LEXER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(PARSER_BIN): $(PARSER_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Génération Bison
$(BUILD_DIR)/parser.tab.c $(BUILD_DIR)/parser.tab.h: $(SRC_DIR)/parser.y | $(BUILD_DIR)
	$(BISON) -d $< -o $(BUILD_DIR)/parser.tab.c

# Compilation générique
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Dépendances spécifiques
$(BUILD_DIR)/parser.tab.o: $(BUILD_DIR)/parser.tab.c $(BUILD_DIR)/parser.tab.h $(INC_DIR)/symbols.h
	$(CC) $(CFLAGS) -c $< -o $@
$(BUILD_DIR)/yylex_adapter.o: $(SRC_DIR)/yylex_adapter.c $(INC_DIR)/lexer.h $(INC_DIR)/symbols.h $(BUILD_DIR)/parser.tab.h
$(BUILD_DIR)/parse_main.o: $(SRC_DIR)/parse_main.c $(BUILD_DIR)/parser.tab.h $(INC_DIR)/ast.h $(INC_DIR)/ast_to_dot.h
$(BUILD_DIR)/lexer.o: $(SRC_DIR)/lexer.c $(INC_DIR)/lexer.h $(INC_DIR)/symbols.h
$(BUILD_DIR)/symbols.o: $(SRC_DIR)/symbols.c $(INC_DIR)/symbols.h
$(BUILD_DIR)/lexer_main.o: $(SRC_DIR)/lexer_main.c $(INC_DIR)/lexer.h $(INC_DIR)/symbols.h

###############################################
# Maintenance
###############################################

.PHONY: all clean rebuild

clean:
	rm -f $(BUILD_DIR)/*.o $(BUILD_DIR)/parser.tab.c $(BUILD_DIR)/parser.tab.h $(LEXER_BIN) $(PARSER_BIN)
	rm -f diff_output.txt actual_results.txt ast.dot ast.png

rebuild: clean all
