TEMPLATE = subdirs

SUBDIRS += src

# Disable with: qmake CONFIG-=build_examples
CONFIG += build_examples
build_examples {
    SUBDIRS += examples_basic
    examples_basic.subdir  = examples/basic
    examples_basic.depends = src
}
