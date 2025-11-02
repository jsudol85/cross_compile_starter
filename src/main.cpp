#include <iostream>
#include "hello.pb.h"
#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    std::cout << "Hello from Windows build! _WIN32 is defined.\n";
#else
    std::cout << "Hello, not a Windows build.\n";
#endif

    GOOGLE_PROTOBUF_VERIFY_VERSION;

    demo::Hello msg;
    msg.set_name("John");
    msg.set_id(70);

  // Serialize to a tiny string buffer
  std::string buf;
  if (!msg.SerializeToString(&buf)) {
    std::cerr << "Serialize failed\n";
    return 1;
  }

  // Round-trip
  demo::Hello out;
  if (!out.ParseFromString(buf)) {
    std::cerr << "Parse failed\n";
    return 1;
  }

  std::cout << "Hello " << out.name() << " (id=" << out.id() << ")\n";

  google::protobuf::ShutdownProtobufLibrary();

    return 0;
}

