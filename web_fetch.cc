#define MAX_CHARACTER_LIMIT 5000
#include "webui/webui.hh"
#include <iostream>
#include <regex>

void validateURL(const std::string& url)
{
    // Only allow HTTPS URLs
    static const std::regex httpsPattern(
        R"(^https://([a-zA-Z0-9-]+\.)+[a-zA-Z]{2,}(:[0-9]{1,5})?([/?#][^\s]*)?$)",
        std::regex::icase
    );

    if (!std::regex_match(url, httpsPattern))
    {
        std::cerr << "Error: Invalid URL or unsafe connection. Only HTTPS URLs are allowed.\n";
        std::exit(EXIT_FAILURE);
    }
}


int main(int argc, char **argv){

    char usage[] = R"(web_fetch takes a single argument, Which is the url of the web page / website you want to fetch, It gives the textual content of that web page or website. And ignores excessive arguments.
    )";

    if (argc == 1){
        std::cout << usage;
        return 0;
    }
    if (argc > 2){
        std::cout << "Ignoring the other arguments. This is completely harmless but if this was meant to be a full url then this might not give the intended results.\n";
    }

    std::string arg = argv[1];

    if (arg == "-d"){
        std::cout << usage;
        return 0;
    }

    validateURL(arg);


    try {

        webui::Window window("Window", 500, 500, "/tmp/betterwebutils-cookies.db", 5000, false);
        window.set_auto_page_load(1500);
        // window.hide();

        window.page_loaded([&window](){
            std::string content = window.execute_js_and_get("(document.body.innerText !== null)? document.body.innerText : 'No content'");

            if (content.length() > MAX_CHARACTER_LIMIT){
                std::cout << "Content: " << content.substr(0, MAX_CHARACTER_LIMIT) << '\n';
            }
            else{
                std::cout << "Content: " << content << '\n';
            }

            window.quit();
        }, 0000);

        window.load_url(
            arg
        );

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