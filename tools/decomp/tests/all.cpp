// every suite of made-up cases: tools/decomp/dtest_run.sh tools/decomp/tests/all.cpp SNAPSHOT
// (DTEST_SUITES=name,name runs only those). A new suite: a header here with its DT_FN lines and DT_SUITE, included
// below; its callees' stand-ins go in standins.h.
#include "../dtest.h"

#include "standins.h"

#include "ai_phys_small.h"
#include "g_ents_small.h"
#include "fe_small.h"
#include "scr_fields.h"
#include "ngl_shader_reg.h"
#include "tiny.h"
#include "ai_game_small3.h"
#include "cg_com_small3.h"
#include "sv_cm_small3.h"
#include "eng_small.h"
#include "rest_small.h"
#include "a1_r21.h"
