#include "include/MethodFactory.hpp"
#include "include/Response.hpp"
#include "include/AMethod.hpp"
#include "include/HttpRequest.hpp"
#include "multiplexing/header.hpp"
#include "include/Dispatcher.hpp"

#include <iostream>

std::vector<Server_block> Conf_File::Servers;std::vector<std::string> Conf_File::tokens;

// void    runTest(const HttpRequest& request)
// {
//     Server_block server;
//     server.root = "./www";

//     Response response = Dispatcher::dispatch(request, server, NULL);

//     std::cout << "Status : "
//               << response.getStatusCode()
//               << " "
//               << response.getReasonPhrase()
//               << std::endl;

//     const std::map<std::string, std::string>& headers = response.getHeaders();

//     for (std::map<std::string, std::string>::const_iterator it = headers.begin();
//          it != headers.end();
//          ++it)
//     {
//         std::cout << it->first << ": " << it->second << std::endl;
//     }

//     std::cout << "Body size : "
//               << response.getBody().size()
//               << std::endl;
// }

int main()
{
    Server_block server;

    server.root = "./www/uploads";

    HttpRequest request;

    request.method = "POST";
    request.path = "/index.html";
    request.version = "HTTP/1.1";
    request.headers["Host"] = "localhost";
    request.body = "Hello Salah! >> Zanana";

    Response response = Dispatcher::dispatch(request, server, NULL);


    std::cout << response.getStatusCode()<< " "<< response.getReasonPhrase()<< std::endl;

    return 0;
}

// int main()
// {
//     // ==========================================================
//     // GET Existing File
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/index.html";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // GET JavaScript
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/app.js";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // GET PNG
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/logo.png";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // GET Unknown Extension
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/test.xyz";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // GET Missing File
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/notfound.txt";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // GET Root Directory
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // GET Directory Without Index
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // GET Path Traversal Attempt
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "GET";
//         req.path = "/../../../../etc/passwd";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // POST Plain Text
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/hello.txt";
//         req.version = "HTTP/1.1";
//         req.body = "Hello from POST";
//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "text/plain";
//         runTest(req);
//     }

//     // ==========================================================
//     // POST Empty Body
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/empty.txt";
//         req.version = "HTTP/1.1";
//         req.body = "";
//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "text/plain";
//         runTest(req);
//     }

//     // ==========================================================
//     // POST Empty Path
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "";
//         req.version = "HTTP/1.1";
//         req.body = "should fail";
//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "text/plain";
//         runTest(req);
//     }

//     // ==========================================================
//     // POST To Non-Existent Parent Directory
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/no/such/dir/file.txt";
//         req.version = "HTTP/1.1";
//         req.body = "should fail 404";
//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "text/plain";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Upload Valid
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/uploads/test.txt";
//         req.version = "HTTP/1.1";

//         req.body =
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"photo\"; filename=\"cat.png\"\r\n"
//             "Content-Type: image/png\r\n"
//             "\r\n"
//             "HELLO_IMAGE_CONTENT\r\n"
//             "------WebKitXYZ--\r\n";

//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data; boundary=----WebKitXYZ";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Upload Multiple Files
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";

//         req.body =
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"file1\"; filename=\"a.txt\"\r\n"
//             "Content-Type: text/plain\r\n"
//             "\r\n"
//             "AAAA\r\n"
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"file2\"; filename=\"b.txt\"\r\n"
//             "Content-Type: text/plain\r\n"
//             "\r\n"
//             "BBBB\r\n"
//             "------WebKitXYZ--\r\n";

//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data; boundary=----WebKitXYZ";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Upload With Non-File Field (no filename)
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";

//         req.body =
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"description\"\r\n"
//             "\r\n"
//             "just a text field\r\n"
//             "------WebKitXYZ--\r\n";

//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data; boundary=----WebKitXYZ";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Missing Boundary
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";

//         req.body =
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"photo\"; filename=\"cat.png\"\r\n"
//             "\r\n"
//             "DATA\r\n"
//             "------WebKitXYZ--\r\n";

//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Malformed Body (no closing delimiter)
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";

//         req.body =
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"photo\"; filename=\"cat.png\"\r\n"
//             "\r\n"
//             "DATA_WITHOUT_CLOSING_BOUNDARY";

//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data; boundary=----WebKitXYZ";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Empty Body
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";
//         req.body = "";
//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data; boundary=----WebKitXYZ";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Target Is Not A Directory
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/index.html";
//         req.version = "HTTP/1.1";

//         req.body =
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"photo\"; filename=\"cat.png\"\r\n"
//             "\r\n"
//             "DATA\r\n"
//             "------WebKitXYZ--\r\n";

//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data; boundary=----WebKitXYZ";
//         runTest(req);
//     }

//     // ==========================================================
//     // Multipart Filename With Path Traversal
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "POST";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";

//         req.body =
//             "------WebKitXYZ\r\n"
//             "Content-Disposition: form-data; name=\"photo\"; filename=\"../../evil.txt\"\r\n"
//             "\r\n"
//             "MALICIOUS\r\n"
//             "------WebKitXYZ--\r\n";

//         req.headers["Host"] = "localhost";
//         req.headers["Content-Type"] = "multipart/form-data; boundary=----WebKitXYZ";
//         runTest(req);
//     }

//     // ==========================================================
//     // DELETE Existing File
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "DELETE";
//         req.path = "/hello.txt";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // DELETE Missing File
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "DELETE";
//         req.path = "/abcdef.txt";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // DELETE Directory
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "DELETE";
//         req.path = "/uploads";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // DELETE Path Traversal Attempt
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "DELETE";
//         req.path = "/../../../../etc/passwd";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // DELETE Empty Path
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "DELETE";
//         req.path = "";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     // ==========================================================
//     // Unknown Method
//     // ==========================================================
//     {
//         HttpRequest req;
//         req.method = "PATCH";
//         req.path = "/hello.txt";
//         req.version = "HTTP/1.1";
//         req.headers["Host"] = "localhost";
//         runTest(req);
//     }

//     return 0;
// }
