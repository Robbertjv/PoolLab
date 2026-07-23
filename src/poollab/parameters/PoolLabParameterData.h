#pragma once

#include <stddef.h>

#include "poollab/models/PoolLabParameter.h"

namespace poollab
{
namespace parameter_data
{

static const PoolLabParameter kPoolLabParameterTable[] =
{
    { true, 290,  4, 730, "Alkalinity",         "2-TA (Liq)",      "Alkalinity M Liq",        "PL Alkalinity",              "TA",        "mg/l (CaCO3)",   "Liquid",      0.0f,   200.0f, 1.0f   },
    { true, 312,  1, 689, "Active Oxygen",      "1-ACT",           "Active Oxygen",           "PL Active Oxygen",           "ACT",       "mg/l O2",        "Tablet",      0.0f,    20.0f, 0.01f  },
    { true, 313,  4, 690, "Alkalinity",         "2-TA",            "Alkalinity M",            "PL Alkalinity",              "TA",        "mg/l CaCO3",     "Tablet",      0.0f,   200.0f, 1.0f   },
    { true, 314,  3, 691, "Aluminium",          "3-ALU",           "Aluminium",               "PL Aluminium",               "ALU",       "mg/l Al3+",      "Tablet",      0.0f,     0.3f, 0.01f  },
    { true, 315,  2, 692, "Ammonia",            "4-AMM",           "Ammonia",                 "PL Ammonia",                 "AMM",       "mg/l NH3",       "Powder Pack", 0.0f,     1.2f, 0.01f  },
    { true, 316,  6, 693, "Bromine",            "5-BRO",           "Bromine",                 "PL Bromine",                 "BRO",       "mg/l Br2",       "Tablet",      0.0f,    13.0f, 0.01f  },
    { true, 317,  6, 694, "Bromine",            "5-BRO (Liq)",     "Bromine Liq",             "PL Bromine",                 "BRO",       "mg/l Br2",       "Liquid",      0.0f,     9.0f, 0.01f  },
    { true, 318, 17, 695, "Hardness",           "6-CH",            "Calcium Hardness",        "PL Calcium Hardness",        "CH",        "mg/l CaCO3",     "Liquid",      0.0f,   500.0f, 1.0f   },
    { true, 319,  9, 696, "Chlorine",           "7-CLA",           "Chloramine",              "PL Monochloramine",          "MCLA",      "mg/l NH2Cl",     "Tablet",      0.0f,     8.7f, 0.01f  },
    { true, 320,  9, 696, "Chlorine",           "7-CLA",           "Chloramine",              "PL Dichloramine",            "DCLA",      "mg/l NHCl2",     "Tablet",      0.0f,    14.5f, 0.01f  },
    { true, 321,  9, 697, "Chlorine",           "8-CL",            "Chlorine",                "PL Chlorine Free",           "FCL",       "mg/l fCl2",      "Tablet",      0.0f,     6.0f, 0.01f  },
    { true, 322,  9, 698, "Chlorine",           "8-CL (Liq)",      "Chlorine Liq",            "PL Chlorine Free",           "FCL",       "mg/l fCl2",      "Liquid",      0.0f,     4.0f, 0.01f  },
    { true, 323,  9, 697, "Chlorine",           "8-CL",            "Chlorine",                "PL Chlorine Combined",       "CCL",       "mg/l cCl2",      "Tablet",      0.0f,     6.0f, 0.01f  },
    { true, 324,  9, 698, "Chlorine",           "8-CL (Liq)",      "Chlorine Liq",            "PL Chlorine Combined",       "CCL",       "mg/l cCl2",      "Liquid",      0.0f,     4.0f, 0.01f  },
    { true, 325,  9, 697, "Chlorine",           "8-CL",            "Chlorine",                "PL Chlorine Total",          "TCL",       "mg/l tCl2",      "Tablet",      0.0f,     6.0f, 0.01f  },
    { true, 326,  9, 698, "Chlorine",           "8-CL (Liq)",      "Chlorine Liq",            "PL Chlorine Total",          "TCL",       "mg/l tCl2",      "Liquid",      0.0f,     4.0f, 0.01f  },
    { true, 327,  9, 699, "Chlorine",           "9-CLHR",          "Chlorine HR KI",          "PL Chlorine HR (KI)",        "CLHR",      "mg/l Cl2",       "Powder Pack", 5.0f,   200.0f, 1.0f   },
    { true, 328, 10, 700, "Chlorine Dioxide",   "10-CLO2",         "Chlorine Dioxide",        "PL Chlorine Dioxide",        "CLO2",      "mg/l ClO2",      "Tablet",      0.0f,    11.0f, 0.01f  },
    { true, 329, 10, 701, "Chlorine Dioxide",   "10-CLO2 (Liq)",   "Chlorine Dioxide Liq",    "PL Chlorine Dioxide",        "CLO2",      "mg/l ClO2",      "Liquid",      0.0f,     7.5f, 0.01f  },
    { true, 330, 22, 702, "Copper",             "11-CU",           "Copper",                  "PL Copper Free",             "FCU",       "mg/l fCu",       "Tablet",      0.0f,     5.0f, 0.01f  },
    { true, 331, 22, 702, "Copper",             "11-CU",           "Copper",                  "PL Copper Total",            "TCU",       "mg/l tCu",       "Tablet",      0.0f,     5.0f, 0.01f  },
    { true, 332, 22, 702, "Copper",             "11-CU",           "Copper",                  "PL Copper Combined",         "CCU",       "mg/l cCu",       "Tablet",      0.0f,     5.0f, 0.01f  },
    { true, 333, 12, 703, "Cyanuric Acid",      "12-CYA",          "Cyanuric Acid",           "PL Cyanuric Acid",           "CYA",       "mg/l CYA",       "Tablet",      0.0f,   100.0f, 1.0f   },
    { true, 334, 40, 704, "Hydrogen Peroxide",  "13-HYDL",         "Hydrogen Peroxide LR",    "PL Hydrogen Peroxide",       "HYDL",      "mg/l H2O2",      "Tablet",      0.0f,     2.4f, 0.01f  },
    { true, 335, 40, 705, "Hydrogen Peroxide",  "14-HYDH",         "Hydrogen Peroxide HR",    "PL Hydrogen Peroxide",       "HYDH",      "mg/l H2O2",      "Tablet",      0.0f,   180.0f, 1.0f   },
    { true, 336, 15, 706, "Iron",               "15-IRON",         "Iron LR",                 "PL Iron",                    "IRON",      "mg/l Fe2+/3+",   "Tablet",      0.0f,     1.0f, 0.01f  },
    { true, 337, 27, 707, "Nitrate",            "16-NTRA",         "Nitrate",                 "PL Nitrate",                 "NTRA",      "mg/l NO3-",      "Powder Pack", 1.0f,    50.0f, 1.0f   },
    { true, 338, 28, 708, "Nitrite",            "17-NITRI",        "Nitrite",                 "PL Nitrite",                 "NITRI",     "mg/l NO2-",      "Powder Pack", 0.0f,     1.5f, 0.01f  },
    { true, 339, 29, 709, "Ozone",              "18-OZON",         "Ozone",                   "PL Ozone",                   "OZON",      "mg/l O3",        "Tablet",      0.0f,     4.0f, 0.01f  },
    { true, 340, 29, 710, "Ozone",              "18-OZON (Liq)",   "Ozone Liq",               "PL Ozone",                   "OZON",      "mg/l O3",        "Liquid",      0.0f,     2.7f, 0.01f  },
    { true, 341, 30, 711, "pH",                 "19-PH",           "pH",                      "PL pH",                      "PH",        "pH",             "Tablet",      6.5f,     8.4f, 0.01f  },
    { true, 342, 30, 712, "pH",                 "19-PH (Liq)",     "pH Liq",                  "PL pH",                      "PH",        "pH",             "Liquid",      6.5f,     8.4f, 0.01f  },
    { true, 343, 31, 713, "PHMB",               "20-PHMB",         "PHMB",                    "PL PHMB",                    "PHMB",      "mg/l PHMB",      "Tablet",      5.0f,    60.0f, 1.0f   },
    { true, 344, 32, 714, "Phosphate",          "21-PPLR",         "Phosphate LR",            "PL Phosphate",               "PPLR",      "mg/l PO4",       "Powder Pack", 0.0f,     4.0f, 0.01f  },
    { true, 345, 32, 715, "Phosphate",          "22-PPHR",         "Phosphate HR",            "PL Phosphate",               "PPHR",      "mg/l PO4",       "Powder Pack", 0.0f,    80.0f, 1.0f   },
    { true, 346, 21, 716, "Potassium",          "23-POT",          "Potassium",               "PL Potassium",               "POT",       "mg/l K+",        "Tablet",      0.7f,    12.0f, 0.1f   },
    { true, 347, 35, 717, "Sulphate",           "24-SULF",         "Sulfate",                 "PL Sulphate",                "SULF",      "mg/l SO4",       "Powder Pack", 5.0f,   100.0f, 1.0f   },
    { true, 348, 17, 718, "Hardness",           "25-TH",           "Total Hardness",          "PL Total Hardness",          "TH",        "mg/l CaCO3",     "Liquid",      0.0f,   500.0f, 1.0f   },
    { true, 349, 52, 719, "Urea",               "26-UREA",         "Urea",                    "PL Urea",                    "UREA",      "mg/l (NH2)2CO",  "Liquid",      0.1f,     2.5f, 0.01f  },
    { true, 350, 41, 720, "Zinc",               "27-ZINC",         "Zinc",                    "PL Zinc",                    "ZINC",      "mg/l Zn2+",      "Tablet",      0.0f,     1.0f, 0.01f  },
    { true, 351,  9, 696, "Chlorine",           "7-CLA",           "Chloramine",              "PL Chlorine Free",           "FCL - CLA", "mg/l fCl2",      "Tablet",      0.0f,     6.0f, 0.01f  }
};

static constexpr size_t kPoolLabParameterCount =
    sizeof(kPoolLabParameterTable) / sizeof(kPoolLabParameterTable[0]);

} // namespace parameter_data
} // namespace poollab
