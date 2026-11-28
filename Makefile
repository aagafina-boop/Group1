CXX      := g++
CXXFLAGS := -Wall -Wextra -std=c++17 -Iinclude

BUILD    := build
TARGET   := kch_pmts
TEST_BIN := test_runner

MODULE_OBJS := $(BUILD)/module1_staff.o $(BUILD)/module2_triage.o \
               $(BUILD)/module3_appointments.o $(BUILD)/module4_records.o

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(MODULE_OBJS) $(BUILD)/main.o
	$(CXX) $(CXXFLAGS) $^ -o $@

$(TEST_BIN): $(MODULE_OBJS) $(BUILD)/test_runner.o
	$(CXX) $(CXXFLAGS) $^ -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

$(BUILD)/%.o: src/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/%.o: tests/%.cpp | $(BUILD)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/module1_staff.o $(BUILD)/main.o $(BUILD)/test_runner.o: include/module1_staff.h
$(BUILD)/module2_triage.o $(BUILD)/main.o $(BUILD)/test_runner.o: include/module2_triage.h
$(BUILD)/module3_appointments.o $(BUILD)/main.o $(BUILD)/test_runner.o: include/module3_appointments.h
$(BUILD)/module4_records.o $(BUILD)/main.o $(BUILD)/test_runner.o: include/module4_records.h

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD) $(TARGET) $(TEST_BIN) kch_phase1 test_phase1