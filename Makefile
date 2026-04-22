CXX = g++


SOURCES = main.cpp parseTreeNode.h Parser.cpp LexicalAnalysis.cpp
HEADERS = Parser.h LexicalAnalysis.h
TARGET = Compiler

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(SOURCES) -o $(TARGET)

.PHONY: clean
clean:
	rm -f $(TARGET)
	
.PHONY: run
run: $(TARGET)
	./$(TARGET)