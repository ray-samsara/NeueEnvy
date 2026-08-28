#include <cstdio>
#include <iostream> // vendor ProgramOptions needs this and it's really annoying

extern "C" {
#include "Envy.h"
}

#include <Vendor/ProgramOptions.hxx/include/ProgramOptions.hxx>

#define ENVY_CMDLINE_VERSION "0.1.0"

auto main(int argc, char *argv[]) -> int
{
  po::parser parser;

  e_task_type_t t;
  std::string i, o;

  parser["version"]
    .abbreviation('v')
    .description("shows version information")
    .callback([&]{
      std::printf("envy - human readable bytecode language\n");
      std::printf("libenvy:\n");
      std::printf("... version: %s\n", LIBENVY_VERSION);
      std::printf("... stage:   %s\n", LIBENVY_DEV_STAGE);
      std::printf("... compiler:\n");
      std::printf("... ... name:    %s\n", LIBENVY_CC);
      std::printf("... ... version: %s\n", LIBENVY_CC_VERSION);
      std::printf("... ... date:    %s\n", LIBENVY_COMPILATION_DATE);
      std::printf("commandline:\n");
      std::printf("... version: %s\n\n", ENVY_CMDLINE_VERSION);
      std::printf("hint: anything enclosed in <> is placeholder info and the compiler wasn't able to pass information from libenvy into the objects\n");
      std::exit(0);
    });

  parser["compile"]
    .abbreviation('c')
    .description("compiles input file into native machine langauge")
    .callback([&]{ t = e_task_compile; });

  parser["simulate"]
    .abbreviation('s')
    .description("simulates input file without compiling it")
    .callback([&]{ t = e_task_simulate; });

  parser["preview-tokens"]
    .abbreviation('p')
    .description("for debugging purposes; pretty print tokens as presented by the ")
    .callback([&]{ t = e_task_previewtokens; });

  parser[""]
    .bind(i);

  parser["output"]
    .abbreviation('o')
    .description("file to write output to (libenvy's e_task_simulate ignores this)")
    .bind(o);

  parser(argc, argv);
  if (argc < 2)
  {
    std::cerr << parser << std::endl;
    return -1;
  }

  const char *c_i = i.c_str();
  const char *c_o = o.c_str();

  e_task_t task = envy_create_new_task(t, c_i, c_o);
  return envy_start_task(&task);
}