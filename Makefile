CXX = g++
CXXFLAGS = -std=c++17 -Iinclude

BUILD = build
BIN = bin

SHARED_OBJS = $(BUILD)/lempel_ziv.o $(BUILD)/token_encoder.o $(BUILD)/bitwriter.o

all: $(BIN)/compress.exe $(BIN)/decompress.exe



$(BUILD)/lempel_ziv.o: src/lempel_ziv.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/token_encoder.o: src/token_encoder.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/bitwriter.o: src/bitwriter.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@



$(BIN)/compress.exe: src/compress.cpp $(SHARED_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN)/decompress.exe: src/decompress.cpp $(SHARED_OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(BUILD)/*.o $(BIN)/*.exe