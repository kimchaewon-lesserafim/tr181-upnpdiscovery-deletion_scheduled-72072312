include ../test_defines.mk

TARGET = run_test
SOURCES += $(wildcard ./*.c)
OBJECTS = $(addprefix $(OBJDIR)/,$(notdir $(SOURCES:.c=.o)))

WRAP_FUNC=-Wl,--wrap=
MOCK_WRAP = hosts_initialize \
			hosts_cleanup \
			get_host \
			open_hostquery

LDFLAGS += -g $(addprefix $(WRAP_FUNC),$(MOCK_WRAP))

LDFLAGS += -lamxut

include ../test_targets.mk
