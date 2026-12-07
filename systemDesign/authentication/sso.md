# sso

## 单点登录的流程
```
user-->web page-->click google login -->redirect 进入到google 登录页面 --> 用户输入 google账号 + google 密码---->

google Authentication  认证成功---->recevie google token


google token 返回 给 web page 网站  -------->google authentication 认证成功 


webpage:
    获取到google token 将google token 保存到对应的session 会话



sessionid---->session --->google token






openID Connect(OIDC)
    OAuth2.0 和 SSO 交集的部分




```

## 场景1
```
Google 账号登录第三方应用(OpenId Connect) 流程


Google:身份提供方(IdP)
我的应用:服务提供方(SP)
它基于 OpenID Connect (OIDC) 协议，本质是 OAuth 2.0 之上的一层身份认证标准




1.进入我的网站
2.点击 google 登录
3.我网站后端返回从定向地址 并传入 state(方伪造参数),
    client_id(应用id) ,请求的权限范围（scope=openid email）以及回调地址（redirect_uri）


3.用户 输入google 账号 + 密码 

4.google 会 将该网站从定向到刚才提供的 redirect_uri，并在URL 附带一个一次性code 码,前端获取到该code

4.前端获取到code 加上字节的client_secret 在后台向google 发起请求
google 验证 无误后 返回ID TOKEN

5.验证与登录
    sub google 唯一Id


```

## 场景2百度
```
用户--------->访问百度--------->点击登录 微信
             百度-------------->向微信请求登录二
二维码<----- 百度返回


用户手机 扫描二维码 --------------------------> 微信认证服务
               百度服务器获取code 码---------------------------微信认证成功

微信 授权服务器
用户 资源拥有者
百度 资源服务器



```