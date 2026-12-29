CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude

TARGET = imageengine
TEST_TARGET = test_runner
TESTFLAGS = -lgtest -lgtest_main -pthread

MAIN = main/main.cpp
IMAGE = src/image.cpp
IMAGE_UTILS = src/imageUtils.cpp
DEFLATE = src/Deflate.cpp
HUFFMAN = src/Huffman.cpp src/FixedHuffman.cpp src/DynamicHuffman.cpp
BITREADER = src/BitReader.cpp
PIXEL = src/rgb.cpp src/rgba.cpp src/gryascale.cpp src/indexed.cpp src/grayscaleAlpha.cpp
IMAGEMATRIX = src/ImageMatrix.cpp
PNGFILTER = src/PngFilter.cpp

SOURCES = $(MAIN) $(IMAGE) $(IMAGE_UTILS) $(DEFLATE) $(HUFFMAN) $(BITREADER) $(PIXEL) $(IMAGEMATRIX) $(PNGFILTER)
TEST_FILES = $(wildcard test/test_*.cpp)
TEST_SUPPORT_SOURCES = $(IMAGE) $(IMAGE_UTILS) $(DEFLATE) $(HUFFMAN) $(BITREADER) $(PIXEL) $(IMAGEMATRIX) $(PNGFILTER)
TEST_SOURCES = $(TEST_FILES) $(TEST_SUPPORT_SOURCES)
TEST_NAMES = $(patsubst test_%,%,$(basename $(notdir $(TEST_FILES))))
TEST_TARGETS = $(addprefix test_,$(TEST_NAMES))
TEST_ALIASES = $(addprefix test,$(TEST_NAMES))
TEST_RUNNERS = $(addprefix test_runner_,$(TEST_NAMES))

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

$(TEST_TARGET): $(TEST_SOURCES)
	$(CXX) $(CXXFLAGS) $(TEST_SOURCES) $(TESTFLAGS) -o $(TEST_TARGET)

test_runner_%: test/test_%.cpp $(TEST_SUPPORT_SOURCES)
	$(CXX) $(CXXFLAGS) $< $(TEST_SUPPORT_SOURCES) $(TESTFLAGS) -o $@

$(TEST_TARGETS): test_%: test_runner_%
	./$<

$(foreach name,$(TEST_NAMES),$(eval test$(name): test_$(name)))

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) $(TEST_RUNNERS)

.PHONY: run test clean $(TEST_TARGETS) $(TEST_ALIASES)
