#include "WebView2.h"
#include "saucer/app.hpp"
#include "saucer/smartview.hpp"
#include "saucer/window.hpp"
#include "Structs.h"

namespace
{
    coco::stray start(saucer::application* app)
    {
        auto window = saucer::window::create(app).value();
        auto webview = saucer::smartview<>::create({.window = window});

        webview->set_url("http://localhost:5005/");
        webview->set_dev_tools(true);

        webview->expose("test", []
        {
            return SomeStruct
            {
                .Name = "YoloSwag",
                .Number = 1337,
                .Condition = true
            };
        });

        webview->expose("testAsync", [](saucer::executor<SomeStruct> executor)
        {
            std::thread([executor = std::move(executor)]
            {
                Sleep(500);
                const SomeStruct s
                {
                    .Name = "YoloSwag",
                    .Number = 1337,
                    .Condition = true
                };

                return executor.resolve(s);
            }).detach();
        });

        window->set_decorations(saucer::window::decoration::partial);

        window->show();
        co_await app->finish();
    }
}

int main()
{
    return saucer::application::create({.id = "example"})->run(start);
}
