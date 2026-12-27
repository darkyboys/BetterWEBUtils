#define MAX_IMAGES 20
#include "webui/webui.hh"
#include <iostream>

int main(int argc, char **argv){

    char usage[] = R"(web_search takes a single argument, Which is the queery you want to search the web for. And ignores excessive arguments.
    )";

    if (argc == 1){
        std::cout << usage;
        return 0;
    }
    if (argc > 2){
        std::cout << "Ignoring the other arguments. This is completely harmless but if this was meant to be a full queery then this might not give the intended results.\n";
    }

    std::string arg = argv[1];

    if (arg == "-d"){
        std::cout << usage;
        return 0;
    }

    try {

        webui::Window window("Window", 500, 500, "/tmp/betterwebutils-cookies.db", 5000, false);

        // window.hide();

        window.load_url(
            "https://duckduckgo.com/?q=" + arg + "&ia=images&iax=images"
        );

        window.page_loaded([&window](){
            std::string content = window.execute_js_and_get_complex(R"(
var str = "";

for (var i = 0;i < document.getElementById("web_content_wrapper").getElementsByTagName("img").length;i++) {
	str += (document.getElementById("web_content_wrapper").getElementsByTagName("img").item(i).src) + "\n";
}

return str;
            )");

            std::string buffer , links;
            int i = 0;
            while (i < 20){
                for (size_t x = 0;x < content.length();x++){
                    if (content[x] == '\n') {
                        i++;
                        break;
                    }
                    buffer += content[x];
                }

                links += buffer + '\n';
                buffer.clear();
            }
            std::cout << "Image links: " << links << '\n';

            window.quit();
        }, 2000);

        window.run();

    }
    catch(webui::BridgeError& err){
        std::cout << "Error: ";
        std::cout << err.what() << '\n';
        return 1;
    }
    catch (...){
        std::cout << "An unknown error occured! Could not perform the search.\n";
        return 1;
    }

}