#include <jni.h>
#include <llama.h>
#include <atomic>
#include <string>
#include <vector>
#include <algorithm>
#include <mutex>
#include <memory>
static llama_model * model=nullptr;
static std::mutex lock;
static std::once_flag init;
static std::atomic<bool> stopped{false};
static std::string bytes(JNIEnv* e,jbyteArray a){ std::string s(e->GetArrayLength(a),'\0'); e->GetByteArrayRegion(a,0,s.size(),reinterpret_cast<jbyte*>(s.data())); return s; }
static jbyteArray output(JNIEnv* e,const std::string& s){ auto a=e->NewByteArray(s.size()); if(a) e->SetByteArrayRegion(a,0,s.size(),reinterpret_cast<const jbyte*>(s.data())); return a; }
static jbyteArray fail(JNIEnv* e,const std::string& s){ e->ThrowNew(e->FindClass("java/lang/IllegalStateException"),s.c_str()); return nullptr; }
extern "C" JNIEXPORT void JNICALL Java_br_com_jgb_jarvis_Engine_stop(JNIEnv*,jclass){stopped=true;}
extern "C" JNIEXPORT void JNICALL Java_br_com_jgb_jarvis_Engine_resetStop(JNIEnv*,jclass){stopped=false;}
extern "C" JNIEXPORT void JNICALL Java_br_com_jgb_jarvis_Engine_unload(JNIEnv*,jclass){std::lock_guard<std::mutex> g(lock); if(model){llama_model_free(model);model=nullptr;}}
extern "C" JNIEXPORT jboolean JNICALL Java_br_com_jgb_jarvis_Engine_load(JNIEnv* e,jclass,jbyteArray path){
 std::lock_guard<std::mutex> g(lock); std::call_once(init,[]{llama_backend_init();});
 if(model){llama_model_free(model);model=nullptr;}
 auto p=llama_model_default_params();p.n_gpu_layers=0;p.use_mmap=true;p.use_mlock=false;
 model=llama_model_load_from_file(bytes(e,path).c_str(),p);return model!=nullptr;
}
extern "C" JNIEXPORT jbyteArray JNICALL Java_br_com_jgb_jarvis_Engine_generate(JNIEnv* e,jclass,jobjectArray roles,jobjectArray messages,jint limit){
 std::lock_guard<std::mutex> g(lock); if(!model)return fail(e,"No model loaded");
 try {
 auto n=e->GetArrayLength(messages); std::vector<std::string> r(n),m(n);std::vector<llama_chat_message> chat(n);
 for(int i=0;i<n;i++){auto ra=(jbyteArray)e->GetObjectArrayElement(roles,i);auto ma=(jbyteArray)e->GetObjectArrayElement(messages,i);r[i]=bytes(e,ra);m[i]=bytes(e,ma);e->DeleteLocalRef(ra);e->DeleteLocalRef(ma);chat[i]={r[i].c_str(),m[i].c_str()};}
 auto tmpl=llama_model_chat_template(model,nullptr);if(!tmpl)return fail(e,"GGUF has no chat template");
 std::vector<char> fmt(65536);int len=llama_chat_apply_template(tmpl,chat.data(),chat.size(),true,fmt.data(),fmt.size());
 if(len<0||len>=static_cast<int>(fmt.size()))return fail(e,"Unsupported chat template or input too long");
 const auto* vocab=llama_model_get_vocab(model);int count=-llama_tokenize(vocab,fmt.data(),len,nullptr,0,true,true);
 if(count<=0||count>1536)return fail(e,"Context too long. Start a new conversation or shorten your message.");
 std::vector<llama_token> tokens(count);if(llama_tokenize(vocab,fmt.data(),len,tokens.data(),count,true,true)<0)return fail(e,"Tokenization failed");
 auto p=llama_context_default_params();p.n_ctx=2048;p.n_batch=256;p.n_ubatch=128;p.n_threads=4;p.n_threads_batch=4;p.abort_callback=[](void*){return stopped.load();};
 std::unique_ptr<llama_context,decltype(&llama_free)> ctx(llama_init_from_model(model,p),llama_free);if(!ctx)return fail(e,"Not enough memory for context");
 std::unique_ptr<llama_sampler,decltype(&llama_sampler_free)> sampler(llama_sampler_chain_init(llama_sampler_chain_default_params()),llama_sampler_free);
 llama_sampler_chain_add(sampler.get(),llama_sampler_init_top_k(40));llama_sampler_chain_add(sampler.get(),llama_sampler_init_top_p(0.9f,1));llama_sampler_chain_add(sampler.get(),llama_sampler_init_temp(0.7f));llama_sampler_chain_add(sampler.get(),llama_sampler_init_dist(LLAMA_DEFAULT_SEED));
 for(int off=0;off<count;off+=256){if(stopped)return output(e,"");if(llama_decode(ctx.get(),llama_batch_get_one(tokens.data()+off,std::min(256,count-off)))){if(stopped)return output(e,"");return fail(e,"Prompt evaluation failed");}}
 std::string result;int max=std::min({(int)limit,512,2048-count-1});
 for(int i=0;i<max&&!stopped;i++){auto t=llama_sampler_sample(sampler.get(),ctx.get(),-1);if(llama_vocab_is_eog(vocab,t))break;char b[512];int k=llama_token_to_piece(vocab,t,b,sizeof(b),0,false);if(k<0){std::vector<char> large(-k);k=llama_token_to_piece(vocab,t,large.data(),large.size(),0,false);if(k>0)result.append(large.data(),k);}else if(k>0)result.append(b,k);if(llama_decode(ctx.get(),llama_batch_get_one(&t,1))){if(stopped)break;return fail(e,"Generation failed");}}
 return output(e,result);
 }catch(const std::exception&){return fail(e,"Native inference error");}catch(...){return fail(e,"Unknown native inference error");}
}
