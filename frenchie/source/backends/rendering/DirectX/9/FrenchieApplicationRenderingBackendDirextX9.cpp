// Application
#include <FrenchieApplicationPlatformBackend.hpp>
#include <FrenchieApplicationRenderingBackend.hpp>

// D3D9
#include <d3d9.h>
#pragma warning( disable : 4996 ) // disable deprecated warning 
#include <strsafe.h>
#pragma warning( default : 4996 )

// STL
#include <iostream>

using namespace Frenchie::Application;

namespace Frenchie
{
    namespace Application
    {
        struct ApplicationRenderingBackendDirectX9Resource
        {
            ApplicationRenderingBackendDirectX9Resource(){}
            virtual ~ApplicationRenderingBackendDirectX9Resource(){}
        };

        struct ApplicationRenderingBackendDirectX9Texture : public ApplicationRenderingBackendDirectX9Resource
        {
            ApplicationRenderingBackendDirectX9Texture(LPDIRECT3DTEXTURE9 _Texture = NULL) : Texture(_Texture){}
            virtual ~ApplicationRenderingBackendDirectX9Texture(){}
            LPDIRECT3DTEXTURE9 Texture{NULL};
        };

        struct ApplicationRenderingBackendDirectX9 : public ApplicationRenderingBackendGraphicsApi
        {
            ApplicationRenderingBackendDirectX9(){}
            virtual ~ApplicationRenderingBackendDirectX9(){}

            // default rendering pipeline properties
            mutable LPDIRECT3D9                         m_D3D                  = NULL;                        // D3D interface
            mutable LPDIRECT3DDEVICE9                   m_Device               = NULL;                        // rendering device
            mutable LPDIRECT3DVERTEXBUFFER9             m_VertexBuffer         = NULL;                        // vertex buffer
            mutable UINT                                m_VertexBufferSize     = 0;                           // vertex buffer size
            mutable LPDIRECT3DINDEXBUFFER9              m_IndexBuffer          = NULL;                        // index buffer
            mutable UINT                                m_IndexBufferSize      = 0;                           // index buffer size
            mutable IDirect3DVertexDeclaration9*        m_VertexDeclaration    = NULL;                        // vertex layout
            mutable IDirect3DStateBlock9*               m_RendererState        = NULL;                        // D3D device renderer state
            mutable gs_color                            m_ClearColor           = gs_color_rgba(0, 0, 0, 0);   // D3D device renderer clear color
            mutable std::optional<gs_2d_boxf>           m_Viewport             = std::optional<gs_2d_boxf>(); // D3D device viewport 
            mutable bool                                m_DeviceLost           = false;                       // D3D device lost event boolean handler
            mutable bool                                m_SceneActive          = false;
            mutable D3DPRESENT_PARAMETERS               m_PresentParameters    = D3DPRESENT_PARAMETERS();     // D3D device scene present parameters

            // framebuffering rendering pipeline properties
            IDirect3DTexture9*                          m_RenderTargetTexture  = NULL; // D3D render target texture
            IDirect3DSurface9*                          m_RenderTargetSurface  = NULL; // D3D render target texture surface
            IDirect3DSurface9*                          m_DepthStencilSurface  = NULL; // D3D render stencil surface
            IDirect3DSurface9*                          m_PreviousRenderTarget = NULL; // D3D render previous target texture
            IDirect3DSurface9*                          m_PreviousDepthStencil = NULL; // D3D render previous stencil surface

            template<typename Type>
            Type* cast_to(const ApplicationRenderingBackendHandle& _Resource)
            {
                return dynamic_cast<Type*>(m_Registry.cast<ApplicationRenderingBackendDirectX9Resource>(_Resource));
            }
        };

        D3DMATRIX gs_convert_transform_from_opengl_to_directx(const gs_mat4f& _Matrix)
        {
            D3DMATRIX result;

            for (int i = 0; i < _Matrix.columns(); i++)
            {
                for (int j = 0; j < _Matrix.rows(); j++)
                {
                    result.m[i][j] = _Matrix[i][j];
                }
            }

            return result;
        }

        typedef Frenchie::Application::ApplicationRenderingBackendMeshVertex      CUSTOMVERTEX;
        typedef Frenchie::Application::ApplicationRenderingBackendMeshVertexIndex CUSTOMINDEX;

        template<typename T>
        void d3d9_release(T*& _Resource)
        {
            if(_Resource == NULL)
                return;

            _Resource->Release();
            _Resource = NULL;
        }

        void d3d9_release_reset_resources(ApplicationRenderingBackendDirectX9* _DirectX9)
        {
            d3d9_release(_DirectX9->m_VertexBuffer);
            d3d9_release(_DirectX9->m_IndexBuffer);
            d3d9_release(_DirectX9->m_VertexDeclaration);
            d3d9_release(_DirectX9->m_RendererState);
            d3d9_release(_DirectX9->m_RenderTargetTexture);
            d3d9_release(_DirectX9->m_RenderTargetSurface);
            d3d9_release(_DirectX9->m_DepthStencilSurface);
            d3d9_release(_DirectX9->m_PreviousRenderTarget);
            d3d9_release(_DirectX9->m_PreviousDepthStencil);
            _DirectX9->m_VertexBufferSize = 0;
            _DirectX9->m_IndexBufferSize  = 0;
        }

        HRESULT d3d9_reset_device(ApplicationRenderingBackendDirectX9* _DirectX9, const gs_2d_boxf* _Viewport)
        {
            if(_Viewport != NULL)
            {
                _DirectX9->m_PresentParameters.BackBufferWidth  = static_cast<UINT>(_Viewport->width());
                _DirectX9->m_PresentParameters.BackBufferHeight = static_cast<UINT>(_Viewport->height());
            }

            d3d9_release_reset_resources(_DirectX9);

            HRESULT result = _DirectX9->m_Device->Reset(&_DirectX9->m_PresentParameters);

            if(FAILED(result))
                return result;

            if(_Viewport != NULL)
            {
                D3DVIEWPORT9 viewport;
                viewport.X = static_cast<DWORD>(_Viewport->Min.x);
                viewport.Y = static_cast<DWORD>(_Viewport->Min.y);
                viewport.Width = static_cast<DWORD>(_Viewport->width());
                viewport.Height = static_cast<DWORD>(_Viewport->height());
                viewport.MinZ = 0.0f;
                viewport.MaxZ = 1.0f;

                result = _DirectX9->m_Device->SetViewport(&viewport);
            }

            return result;
        }
    }
}

bool ApplicationRenderingBackend::awake(const std::any& _Stuff)
{
    HWND hWnd;

    try
    {
        hWnd = std::any_cast<HWND>(_Stuff);
    }
    catch(...)
    {
        return false;
    }

    if(hWnd == NULL)
        return false;
    
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 =
        std::dynamic_pointer_cast<ApplicationRenderingBackendDirectX9>(m_Api = std::make_shared<ApplicationRenderingBackendDirectX9>());

    // Create the D3D object.
    if(NULL == (DirectX9->m_D3D = Direct3DCreate9(D3D_SDK_VERSION)))
    {
        quit();
        return false;
    }

    // Set up the structure used to create the D3DDevice
    ZeroMemory(&DirectX9->m_PresentParameters, sizeof(DirectX9->m_PresentParameters));
    DirectX9->m_PresentParameters.Windowed               = TRUE;
    DirectX9->m_PresentParameters.SwapEffect             = D3DSWAPEFFECT_DISCARD;
    DirectX9->m_PresentParameters.BackBufferFormat       = D3DFMT_A8R8G8B8;
    DirectX9->m_PresentParameters.EnableAutoDepthStencil = TRUE;
    DirectX9->m_PresentParameters.AutoDepthStencilFormat = D3DFMT_D24S8;

    const D3DMULTISAMPLE_TYPE sampleTypes[] =
    {
        D3DMULTISAMPLE_8_SAMPLES,
        D3DMULTISAMPLE_4_SAMPLES,
        D3DMULTISAMPLE_2_SAMPLES,
        D3DMULTISAMPLE_NONE
    };

    for(const D3DMULTISAMPLE_TYPE sampleType : sampleTypes)
    {
        if(sampleType == D3DMULTISAMPLE_NONE)
        {
            DirectX9->m_PresentParameters.MultiSampleType = D3DMULTISAMPLE_NONE;
            DirectX9->m_PresentParameters.MultiSampleQuality = 0;
            break;
        }

        DWORD colorQualityLevels = 0;
        DWORD depthQualityLevels = 0;

        if(
            // check that device back buffer supports multisampling
            SUCCEEDED(DirectX9->m_D3D->CheckDeviceMultiSampleType(
                D3DADAPTER_DEFAULT,
                D3DDEVTYPE_HAL,
                DirectX9->m_PresentParameters.BackBufferFormat,
                TRUE,
                sampleType,
                &colorQualityLevels)) &&

            // check that device depth-stencil buffer supports multisampling
            SUCCEEDED(DirectX9->m_D3D->CheckDeviceMultiSampleType(
                D3DADAPTER_DEFAULT,
                D3DDEVTYPE_HAL,
                DirectX9->m_PresentParameters.AutoDepthStencilFormat,
                TRUE,
                sampleType,
                &depthQualityLevels)) &&
            colorQualityLevels > 0 &&
            depthQualityLevels > 0)
        {
            DirectX9->m_PresentParameters.MultiSampleType    = sampleType;
            DirectX9->m_PresentParameters.MultiSampleQuality = (colorQualityLevels < depthQualityLevels ? colorQualityLevels : depthQualityLevels) - 1;
            break;
        }
    }

    // Create the D3DDevice
    if(FAILED(DirectX9->m_D3D->CreateDevice(
        D3DADAPTER_DEFAULT,
        D3DDEVTYPE_HAL,
        hWnd,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING,
        &DirectX9->m_PresentParameters, &DirectX9->m_Device)))
    {
        quit();
        return false;
    }

    return true;
}

void ApplicationRenderingBackend::begin_render(ApplicationRenderingBackendRenderingTarget* _Target)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();
    
    if(DirectX9 == NULL || DirectX9->m_Device == NULL)
        return;

    HRESULT HResult;

    // handle lost D3D9 device
    if (DirectX9->m_DeviceLost)
    {
        const HRESULT cooperativeLevel = DirectX9->m_Device->TestCooperativeLevel();
        if(cooperativeLevel == D3DERR_DEVICELOST)
        {
            ::Sleep(10);
            return;
        }

        if(cooperativeLevel == D3DERR_DEVICENOTRESET)
        {
            const gs_2d_boxf* viewport = DirectX9->m_Viewport.has_value() ? &DirectX9->m_Viewport.value() : NULL;

            if(const HRESULT resetResult =
                d3d9_reset_device(DirectX9.get(), viewport); FAILED(resetResult))
            {
                #if defined(DEBUG) || defined(_DEBUG)
                std::cerr << "[D3D9] could not reset lost device " << resetResult << "\n";
                #endif
                ::Sleep(10);
                return;
            }

            DirectX9->m_Viewport.reset();
        }
        else if(FAILED(cooperativeLevel))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] device cooperative-level check failed " << cooperativeLevel << "\n";
            #endif
            return;
        }

        DirectX9->m_DeviceLost = false;
    }

    // handle viewport resize
    if(DirectX9->m_Viewport.has_value())
    {
        const HRESULT resetResult = d3d9_reset_device(DirectX9.get(), &DirectX9->m_Viewport.value());
        if(FAILED(resetResult))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not resize render viewport " << resetResult << "\n";
            #endif
            DirectX9->m_DeviceLost = true;
            return;
        }

        DirectX9->m_Viewport.reset();
    }

    // backup the DX9 state
    if(DirectX9->m_RendererState != NULL)
    {
        DirectX9->m_RendererState->Release();
        DirectX9->m_RendererState = NULL;
    }

    HResult = DirectX9->m_Device->CreateStateBlock(D3DSBT_ALL, &DirectX9->m_RendererState);
    if(FAILED(HResult))
    {
        #if defined(DEBUG) || defined(_DEBUG)
        std::cerr << "[D3D9] could not create render state " << HResult << "\n";
        #endif

        return;
    }
    HResult = DirectX9->m_RendererState->Capture();
    if(FAILED(HResult))
    {
        #if defined(DEBUG) || defined(_DEBUG)
        std::cerr << "[D3D9] could not capture render state " << HResult << "\n";
        #endif
        d3d9_release(DirectX9->m_RendererState);
        return;
    }

    // manage vertex declaration
    if(DirectX9->m_VertexDeclaration == NULL)
    {
        // Declare mesh vertex
        D3DVERTEXELEMENT9 VertexColElements[] =
        {
            {0, sizeof(float) * 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
            {0, sizeof(float) * 3, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
            {0, sizeof(float) * 5, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR,  0},
            D3DDECL_END(),
        };

        HResult = DirectX9->m_Device->CreateVertexDeclaration(VertexColElements, &DirectX9->m_VertexDeclaration);
        if(FAILED(HResult))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not create vertex declaration " << HResult << "\n";
            #endif

            return;
        }

        if(FAILED(HResult = DirectX9->m_Device->SetVertexDeclaration(DirectX9->m_VertexDeclaration)) ||
           FAILED(HResult = DirectX9->m_Device->SetPixelShader(NULL)) ||
           FAILED(HResult = DirectX9->m_Device->SetVertexShader(NULL)))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not set vertex declaration or shaders " << HResult << "\n";
            #endif
            return;
        }
    }

    // manage previous render targets
    if(FAILED(HResult = DirectX9->m_Device->GetRenderTarget(0, &DirectX9->m_PreviousRenderTarget)) ||
       FAILED(HResult = DirectX9->m_Device->GetDepthStencilSurface(&DirectX9->m_PreviousDepthStencil)))
    {
        #if defined(DEBUG) || defined(_DEBUG)
        std::cerr << "[D3D9] could not save current render targets " << HResult << "\n";
        #endif
        return;
    }

    // setup new render targets
    if((DirectX9->m_RenderingTarget = _Target) != NULL)
    {
        // retrieve framebuffer size
        int width  = ApplicationPlatformBackend::get_window_size().x;
        int height = ApplicationPlatformBackend::get_window_size().y;
        if(width <= 0 || height <= 0)
            return;

        // create a render target texture in the default Pool
        if(FAILED(HResult = DirectX9->m_Device->CreateTexture(width, height, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &DirectX9->m_RenderTargetTexture, NULL)))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not create renderer target texture " << HResult << "\n";
            #endif

            return;
        }

        // get the top-level surface to use as the actual frame buffer target and create stencil render target
        if(FAILED(HResult = DirectX9->m_RenderTargetTexture->GetSurfaceLevel(0, &DirectX9->m_RenderTargetSurface)))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not get renderer target surface " << HResult << "\n";
            #endif
            return;
        }
        if(FAILED(HResult = DirectX9->m_Device->CreateDepthStencilSurface(width, height, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, TRUE, &DirectX9->m_DepthStencilSurface, NULL)))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not create depth stencil surface " << HResult << "\n";
            #endif

            return;
        }

        if(FAILED(HResult = DirectX9->m_Device->SetRenderTarget(0, DirectX9->m_RenderTargetSurface)) ||
           FAILED(HResult = DirectX9->m_Device->SetDepthStencilSurface(DirectX9->m_DepthStencilSurface)))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not set render targets " << HResult << "\n";
            #endif
            return;
        }
    }

    // setup current render state
    DirectX9->m_Device->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    DirectX9->m_Device->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE);
    DirectX9->m_Device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    DirectX9->m_Device->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESS);

    DirectX9->m_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    DirectX9->m_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE); // I DON'T KNOW HOW TO ENABLE CULLING HERE CORRECTLY ...
    
    // alpha blending
    DirectX9->m_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    DirectX9->m_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    DirectX9->m_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    DirectX9->m_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
    
    DirectX9->m_Device->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
    DirectX9->m_Device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    DirectX9->m_Device->SetRenderState(D3DRS_RANGEFOGENABLE, FALSE);
    DirectX9->m_Device->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
    DirectX9->m_Device->SetRenderState(D3DRS_STENCILENABLE, TRUE);
    DirectX9->m_Device->SetRenderState(D3DRS_CLIPPING, TRUE);
    DirectX9->m_Device->SetRenderState(D3DRS_LIGHTING, FALSE);

    DirectX9->m_Device->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, TRUE);
    
    DirectX9->m_Device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    DirectX9->m_Device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    DirectX9->m_Device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    
    DirectX9->m_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    DirectX9->m_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    DirectX9->m_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

    DirectX9->m_Device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE);
    DirectX9->m_Device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE);

    // clear back buffer
    HResult = DirectX9->m_Device->BeginScene();
    if(FAILED(HResult))
    {
        #if defined(DEBUG) || defined(_DEBUG)
        std::cerr << "[D3D9] could not begin render scene " << HResult << "\n";
        #endif
        return;
    }

    DirectX9->m_SceneActive = true;

    HResult = DirectX9->m_Device->Clear(
        0,
        NULL,
        D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL,
        D3DCOLOR_RGBA(
            gs_color_rgba_get_r(DirectX9->m_ClearColor),
            gs_color_rgba_get_g(DirectX9->m_ClearColor),
            gs_color_rgba_get_b(DirectX9->m_ClearColor),
            gs_color_rgba_get_a(DirectX9->m_ClearColor)),
        1.0f,
        0);

    if(FAILED(HResult))
    {
        #if defined(DEBUG) || defined(_DEBUG)
        std::cerr << "[D3D9] could not clear render target " << HResult << "\n";
        #endif
    }
}

void ApplicationRenderingBackend::end_render()
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();

    if(DirectX9 == NULL || DirectX9->m_Device == NULL)
        return;

    const bool sceneWasActive = DirectX9->m_SceneActive;

    if(sceneWasActive)
    {
        DirectX9->m_SceneActive = false;

        if(const HRESULT result = DirectX9->m_Device->EndScene(); FAILED(result))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not end render scene " << result << "\n";
            #endif
            DirectX9->m_DeviceLost = (result == D3DERR_DEVICELOST);
        }
    }

    // Present the backbuffer contents to the display if there is no any target texture
    if(sceneWasActive && DirectX9->m_RenderingTarget == NULL)
    {
        const HRESULT result = DirectX9->m_Device->Present(NULL, NULL, NULL, NULL);
        if(result == D3DERR_DEVICELOST)
            DirectX9->m_DeviceLost = true;
        else if(FAILED(result))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not present frame " << result << "\n";
            #endif
        }
    }

    if(sceneWasActive && DirectX9->m_RenderingTarget != NULL && DirectX9->m_RenderTargetSurface != NULL)
    {
        IDirect3DSurface9* systemSurface = NULL;
        D3DSURFACE_DESC    desc;
        HRESULT            result = DirectX9->m_RenderTargetSurface->GetDesc(&desc);
        
        if(SUCCEEDED(result))
            result = DirectX9->m_Device->CreateOffscreenPlainSurface(desc.Width, desc.Height, desc.Format, D3DPOOL_SYSTEMMEM, &systemSurface, NULL);
        
        if(SUCCEEDED(result))
            result = DirectX9->m_Device->GetRenderTargetData(DirectX9->m_RenderTargetSurface, systemSurface);

        if(FAILED(result))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not read back render target " << result << "\n";
            #endif
        }
        else
        {
            ApplicationRenderingBackendDirectX9Texture* texture =
                DirectX9->m_RenderingTarget->FrameBufferTexture.has_value()
                    ? DirectX9->cast_to<ApplicationRenderingBackendDirectX9Texture>(DirectX9->m_RenderingTarget->FrameBufferTexture->Ptr)
                        : NULL;

            LPDIRECT3DTEXTURE9 managedTexture = texture != NULL ? texture->Texture : NULL;

            bool createdTexture = false;

            if(
                texture          == NULL                                                             ||
                texture->Texture == NULL                                                             ||
                DirectX9->m_RenderingTarget->FrameBufferTexture->Width  != static_cast<int>(desc.Width) ||
                DirectX9->m_RenderingTarget->FrameBufferTexture->Height != static_cast<int>(desc.Height))
            {
                result         = DirectX9->m_Device->CreateTexture(desc.Width, desc.Height, 1, 0, desc.Format, D3DPOOL_MANAGED, &managedTexture, NULL);
                createdTexture = SUCCEEDED(result);
            }

            IDirect3DSurface9* managedSurface = NULL;

            if(SUCCEEDED(result))
                result = managedTexture->GetSurfaceLevel(0, &managedSurface);

            D3DLOCKED_RECT sourceRect = {};
            D3DLOCKED_RECT destinationRect = {};
            bool sourceLocked = false;
            bool destinationLocked = false;
            if(SUCCEEDED(result))
            {
                result = systemSurface->LockRect(&sourceRect, NULL, D3DLOCK_READONLY);
                sourceLocked = SUCCEEDED(result);
            }
            if(SUCCEEDED(result))
            {
                result = managedSurface->LockRect(&destinationRect, NULL, 0);
                destinationLocked = SUCCEEDED(result);
            }
            if(SUCCEEDED(result))
            {
                const size_t rowBytes = static_cast<size_t>(desc.Width) * 4;
                if(sourceRect.Pitch < 0 || destinationRect.Pitch < 0 ||
                   static_cast<size_t>(sourceRect.Pitch) < rowBytes ||
                   static_cast<size_t>(destinationRect.Pitch) < rowBytes)
                {
                    result = D3DERR_INVALIDCALL;
                }
                else
                {
                    const BYTE* source = static_cast<const BYTE*>(sourceRect.pBits);
                    BYTE* destination = static_cast<BYTE*>(destinationRect.pBits);
                    for(UINT row = 0; row < desc.Height; ++row)
                    {
                        memcpy(destination, source, rowBytes);
                        source += sourceRect.Pitch;
                        destination += destinationRect.Pitch;
                    }
                }
            }

            if(destinationLocked)
            {
                const HRESULT unlockResult = managedSurface->UnlockRect();
                if(SUCCEEDED(result) && FAILED(unlockResult))
                    result = unlockResult;
            }
            if(sourceLocked)
            {
                const HRESULT unlockResult = systemSurface->UnlockRect();
                if(SUCCEEDED(result) && FAILED(unlockResult))
                    result = unlockResult;
            }

            d3d9_release(managedSurface);
            if(FAILED(result))
            {
                #if defined(DEBUG) || defined(_DEBUG)
                std::cerr << "[D3D9] could not update framebuffer texture " << result << "\n";
                #endif
                if(createdTexture)
                    d3d9_release(managedTexture);
            }
            else if(createdTexture)
            {
                const ApplicationRenderingBackendTexture previousTexture =
                    DirectX9->m_RenderingTarget->FrameBufferTexture.value_or(ApplicationRenderingBackendTexture());
                const ApplicationRenderingBackendTexture newTexture(
                    DirectX9->m_Registry.create(new ApplicationRenderingBackendDirectX9Texture(managedTexture)),
                    desc.Width,
                    desc.Height,
                    gs_color_rgba(255, 255, 255, 255));
                DirectX9->m_RenderingTarget->FrameBufferTexture = newTexture;
                if(!previousTexture.is_null())
                    destroy_texture(previousTexture);
            }
        }

        d3d9_release(systemSurface);
    }

    // Restore the DX9 state.
    if(DirectX9->m_RendererState != NULL)
    {
        const HRESULT result = DirectX9->m_RendererState->Apply();
        if(FAILED(result))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not restore render state " << result << "\n";
            #endif
        }
        d3d9_release(DirectX9->m_RendererState);
    }

    if(DirectX9->m_PreviousRenderTarget != NULL)
    {
        const HRESULT result = DirectX9->m_Device->SetRenderTarget(0, DirectX9->m_PreviousRenderTarget);
        if(FAILED(result))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not restore render target " << result << "\n";
            #endif
        }
        DirectX9->m_PreviousRenderTarget->Release();
        DirectX9->m_PreviousRenderTarget = NULL;
    }

    if(DirectX9->m_PreviousDepthStencil != NULL)
    {
        const HRESULT result = DirectX9->m_Device->SetDepthStencilSurface(DirectX9->m_PreviousDepthStencil);
        if(FAILED(result))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not restore depth stencil surface " << result << "\n";
            #endif
        }
        DirectX9->m_PreviousDepthStencil->Release();
        DirectX9->m_PreviousDepthStencil = NULL;
    }

    // clean-up framebuffer rendering pipeline
    d3d9_release(DirectX9->m_RenderTargetTexture);
    d3d9_release(DirectX9->m_RenderTargetSurface);
    d3d9_release(DirectX9->m_DepthStencilSurface);
    DirectX9->m_RenderingTarget = NULL;
}

void ApplicationRenderingBackend::quit()
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();

    if(DirectX9 == NULL)
        return;

    // destroy resources
    // all destroy functions release resources and remove their opaque handles out-of registry
    // opaque handles removal does not change internal registry buffers, so, it's safe
    DirectX9->m_Registry.each(
        [](const auto& _Resource)
        {
            destroy_texture(_Resource);
        }
    );

    // clean-up default rendering pipeline
    if(DirectX9->m_DefaultFont.has_value())
        destroy_font(DirectX9->m_DefaultFont.value());

    if(DirectX9->m_DefaultTexture.has_value())
        destroy_texture(DirectX9->m_DefaultTexture.value());

    d3d9_release_reset_resources(DirectX9.get());
    d3d9_release(DirectX9->m_Device);
    d3d9_release(DirectX9->m_D3D);
    DirectX9->m_SceneActive     = false;
    DirectX9->m_DeviceLost      = false;
    DirectX9->m_RenderingTarget = NULL;
    m_Api.reset();
}

ApplicationRenderingBackendTexture ApplicationRenderingBackend::construct_texture(
    const unsigned char*                             _RawBuffer,
    const int                                        _Width,
    const int                                        _Height,
    const ApplicationRenderingBackendTextureFormat   _Format,
    const ApplicationRenderingBackendTextureWrapMode _Wrap,
    const ApplicationRenderingBackendTextureFilter   _Filter)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();

    if(DirectX9 == NULL || DirectX9->m_Device == NULL || _Width <= 0 || _Height <= 0)
        return ApplicationRenderingBackendTexture();

    D3DFORMAT textureFormat;
    switch(_Format)
    {
    case ApplicationRenderingBackendTextureFormat_::ApplicationRenderingBackendTextureFormat_ALPHA:
        textureFormat = D3DFMT_A8;
        break;
    case ApplicationRenderingBackendTextureFormat_::ApplicationRenderingBackendTextureFormat_RGB:
    case ApplicationRenderingBackendTextureFormat_::ApplicationRenderingBackendTextureFormat_RGBA:
        textureFormat = D3DFMT_A8R8G8B8;
        break;
    default:
        return ApplicationRenderingBackendTexture();
    }

    const UINT width         = static_cast<UINT>(_Width);
    const UINT height        = static_cast<UINT>(_Height);
    const UINT bytesPerPixel = _Format == ApplicationRenderingBackendTextureFormat_::ApplicationRenderingBackendTextureFormat_ALPHA ? 1 : 4;

    LPDIRECT3DTEXTURE9 pTexture = NULL;
    HRESULT            result   = DirectX9->m_Device->CreateTexture(width, height, 1, 0, textureFormat, D3DPOOL_MANAGED, &pTexture, NULL);
    
    if(FAILED(result))
    {
        #if defined(DEBUG) || defined(_DEBUG)
        std::cerr << "[D3D9] could not create texture " << result << "\n";
        #endif
        return ApplicationRenderingBackendTexture();
    }

    if(_RawBuffer != NULL)
    {
        D3DLOCKED_RECT lockedRect = {};
        
        if(result = pTexture->LockRect(0, &lockedRect, NULL, 0); FAILED(result))
        {
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not lock texture " << result << "\n";
            #endif
            d3d9_release(pTexture);
            return ApplicationRenderingBackendTexture();
        }

        const bool alphaOnly      = _Format == ApplicationRenderingBackendTextureFormat_::ApplicationRenderingBackendTextureFormat_ALPHA;
        const UINT sourceChannels = static_cast<UINT>(_Format);
        const UINT rowBytes       = width * bytesPerPixel;

        if(lockedRect.Pitch < 0 || static_cast<UINT>(lockedRect.Pitch) < rowBytes)
        {
            result = D3DERR_INVALIDCALL;
        }
        else if(alphaOnly)
        {
            const unsigned char* source      = _RawBuffer;
            unsigned char*       destination = static_cast<unsigned char*>(lockedRect.pBits);

            for(UINT row = 0; row < height; ++row)
            {
                memcpy(destination, source, width);
                source += width;
                destination += lockedRect.Pitch;
            }
        }
        else
        {
            const unsigned char* source      = _RawBuffer;
            unsigned char*       destination = static_cast<unsigned char*>(lockedRect.pBits);
            
            for(UINT row = 0; row < height; ++row)
            {
                for(UINT column = 0; column < width; ++column)
                {
                    destination[column * 4 + 0] = source[column * sourceChannels + 2];
                    destination[column * 4 + 1] = source[column * sourceChannels + 1];
                    destination[column * 4 + 2] = source[column * sourceChannels + 0];
                    destination[column * 4 + 3] = sourceChannels == 4 ? source[column * sourceChannels + 3] : 255;
                }

                source += width * sourceChannels;
                destination += lockedRect.Pitch;
            }
        }

        const HRESULT unlockResult = pTexture->UnlockRect(0);
        if(FAILED(result) || FAILED(unlockResult))
        {
            if(SUCCEEDED(result))
                result = unlockResult;
            #if defined(DEBUG) || defined(_DEBUG)
            std::cerr << "[D3D9] could not upload texture pixels " << result << "\n";
            #endif
            d3d9_release(pTexture);
            return ApplicationRenderingBackendTexture();
        }
    }

    return ApplicationRenderingBackendTexture(
        DirectX9->m_Registry.create(new ApplicationRenderingBackendDirectX9Texture(pTexture)),
        _Width,
        _Height,
        gs_color_rgba(255, 255, 255, 255),
        _Format, _Wrap, _Filter);
}

void ApplicationRenderingBackend::destroy_texture(const ApplicationRenderingBackendTexture& _Texture)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX = graphics_api<ApplicationRenderingBackendDirectX9>();
    
    if(DirectX == NULL || _Texture.is_null())
        return;

    if(ApplicationRenderingBackendDirectX9Texture* texture =
        DirectX->cast_to<ApplicationRenderingBackendDirectX9Texture>(_Texture.Ptr); texture != NULL)
    {
        if(texture->Texture != NULL)
            texture->Texture->Release();

        delete texture;
    }

    DirectX->m_Registry.remove(_Texture.Ptr);
}

bool ApplicationRenderingBackend::load_mesh(
    const ApplicationRenderingBackendMeshVertex*      _Vertexes,
    const ApplicationRenderingBackendMeshVertexIndex  _VertexesCount,
    const ApplicationRenderingBackendMeshVertexIndex* _Indexes,
    const ApplicationRenderingBackendMeshVertexIndex  _IndexesCount)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();
    
    if(DirectX9 == NULL || DirectX9->m_Device == NULL || _Vertexes == NULL || _Indexes == NULL || _VertexesCount <= 0 || _IndexesCount <= 0)
        return false;

    // manage buffers
    {
        if(DirectX9->m_VertexBuffer == NULL || DirectX9->m_IndexBuffer == NULL || DirectX9->m_VertexBufferSize < _VertexesCount || DirectX9->m_IndexBufferSize < _IndexesCount)
        {
            if(DirectX9->m_VertexBuffer != NULL)
            {
                DirectX9->m_VertexBuffer->Release();
                DirectX9->m_VertexBuffer = NULL;
            }

            if(DirectX9->m_IndexBuffer != NULL)
            {
                DirectX9->m_IndexBuffer->Release();
                DirectX9->m_IndexBuffer = NULL;
            }

            if(FAILED(DirectX9->m_Device->CreateVertexBuffer(sizeof(CUSTOMVERTEX) * _VertexesCount, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &DirectX9->m_VertexBuffer, NULL)))
                return false;
            else
                DirectX9->m_VertexBufferSize = _VertexesCount;

            if(FAILED(DirectX9->m_Device->CreateIndexBuffer(sizeof(CUSTOMINDEX) * _IndexesCount, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, sizeof(CUSTOMINDEX) == 2 ? D3DFMT_INDEX16 : D3DFMT_INDEX32, D3DPOOL_DEFAULT, &DirectX9->m_IndexBuffer, NULL)))
                return false;
            else
                DirectX9->m_IndexBufferSize  = _IndexesCount;
        }
    }

    // write buffers
    {
        // write
        CUSTOMVERTEX* pVertices;
        if(FAILED(DirectX9->m_VertexBuffer->Lock(0, sizeof(CUSTOMVERTEX) * _VertexesCount, (void**)&pVertices, D3DLOCK_DISCARD)))
            return false;

        // adjust colors of mesh points
        for (int i = 0; i < _VertexesCount; i++)
        {
            gs_color color = _Vertexes[i].Color;

            pVertices[i].Position[0] = _Vertexes[i].Position[0];
            pVertices[i].Position[1] = _Vertexes[i].Position[1];
            pVertices[i].Position[2] = _Vertexes[i].Position[2];

            pVertices[i].UV[0] = _Vertexes[i].UV[0];
            pVertices[i].UV[1] = _Vertexes[i].UV[1];

            pVertices[i].Color = D3DCOLOR_RGBA(gs_color_rgba_get_r(color), gs_color_rgba_get_g(color), gs_color_rgba_get_b(color), gs_color_rgba_get_a(color));
        }

        DirectX9->m_VertexBuffer->Unlock();

        VOID* pIndexes;
        if(FAILED(DirectX9->m_IndexBuffer->Lock(0, sizeof(CUSTOMINDEX) * _IndexesCount, (void**)&pIndexes, D3DLOCK_DISCARD)))
            return false;

        memcpy(pIndexes, _Indexes, sizeof(CUSTOMINDEX) * _IndexesCount);
        DirectX9->m_IndexBuffer->Unlock();
    }

    if(DirectX9->m_VertexBuffer == NULL || DirectX9->m_IndexBuffer == NULL)
        return false;

    DirectX9->m_Device->SetStreamSource(0, DirectX9->m_VertexBuffer, 0, sizeof(CUSTOMVERTEX));
    DirectX9->m_Device->SetIndices(DirectX9->m_IndexBuffer);

    return true;
}

void ApplicationRenderingBackend::render_mesh(
    const ApplicationRenderingBackendMeshVertexIndex _SourceMeshVertex,
    const ApplicationRenderingBackendMeshVertexIndex _TargetMeshVertex,
    const ApplicationRenderingBackendTexture&        _Texture,
    const gs_mat4f&                                  _Model,
    const gs_mat4f&                                  _View,
    const gs_mat4f&                                  _Projection)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();
    
    if(DirectX9 == NULL || DirectX9->m_Device == NULL || _TargetMeshVertex <= _SourceMeshVertex)
        return;

    D3DMATRIX mat_world      = gs_convert_transform_from_opengl_to_directx(_Model);
    D3DMATRIX mat_camera     = gs_convert_transform_from_opengl_to_directx(_View);
    D3DMATRIX mat_projection = gs_convert_transform_from_opengl_to_directx(_Projection);

    if(!_Texture.is_null())
    {
        // setup texture wrap mode
        switch (_Texture.Wrap)
        {
            case ApplicationRenderingBackendTextureWrapMode_::ApplicationRenderingBackendTextureWrapMode_Repeat:
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                break;
            
            case ApplicationRenderingBackendTextureWrapMode_::ApplicationRenderingBackendTextureWrapMode_Mirrored:
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_MIRROR);
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_MIRROR);
                break;

            case ApplicationRenderingBackendTextureWrapMode_::ApplicationRenderingBackendTextureWrapMode_ClampToEdge:
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                break;

            case ApplicationRenderingBackendTextureWrapMode_::ApplicationRenderingBackendTextureWrapMode_ClampToBorder:
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_BORDER);
                DirectX9->m_Device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_BORDER);
                break;
            default:
                break;
        }

        // set filter
        switch (_Texture.Filter)
        {
        case ApplicationRenderingBackendTextureFilter_::ApplicationRenderingBackendTextureFilter_Linear:
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            break;
        
        case ApplicationRenderingBackendTextureFilter_::ApplicationRenderingBackendTextureFilter_Nearest:
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            break;

        default:
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
            DirectX9->m_Device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            break;
        }

        if(ApplicationRenderingBackendDirectX9Texture* texture =
            DirectX9->cast_to<ApplicationRenderingBackendDirectX9Texture>(_Texture.Ptr); texture != NULL && texture->Texture != NULL)
        {
            DirectX9->m_Device->SetTexture(0, texture->Texture);
        }
    }

    DirectX9->m_Device->SetTransform(D3DTS_WORLD, &mat_world);
    DirectX9->m_Device->SetTransform(D3DTS_VIEW, &mat_camera);
    DirectX9->m_Device->SetTransform(D3DTS_PROJECTION, &mat_projection);

    DirectX9->m_Device->DrawIndexedPrimitive(
        D3DPT_TRIANGLELIST,
        0,
        _SourceMeshVertex,
        _TargetMeshVertex - _SourceMeshVertex,
        _SourceMeshVertex,
        (_TargetMeshVertex - _SourceMeshVertex) / 3);

    if(!_Texture.is_null())
        DirectX9->m_Device->SetTexture(0, NULL); // Unbind to prevent leaks
}

void ApplicationRenderingBackend::set_viewport(const gs_vec2f& _Position, const gs_vec2f& _Size)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();

    if(DirectX9 != NULL)
        DirectX9->m_Viewport = gs_2d_boxf(_Position, _Position + _Size);
}

void ApplicationRenderingBackend::clear_color(const gs_color _Color)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();

    if(DirectX9 != NULL)
        DirectX9->m_ClearColor = _Color;
}

void ApplicationRenderingBackend::scissor_box(const gs_2d_boxf& _ClippingRect)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();

    if(DirectX9 == NULL)
        return;

    gs_vec2f   displayScale = ApplicationPlatformBackend::get_window_framebuffer_size() / ApplicationPlatformBackend::get_window_size();
    gs_2d_boxf clippingBox  = gs_2d_boxf(_ClippingRect.Min * displayScale, _ClippingRect.Max * displayScale);

    RECT scissorRect;
    SetRect(
        &scissorRect,
        (int)clippingBox.Min.x,
        (int)clippingBox.Min.y,
        (int)(clippingBox.Min.x + clippingBox.width()),
        (int)(clippingBox.Min.y + clippingBox.height()));

    DirectX9->m_Device->SetScissorRect(&scissorRect);
}

void ApplicationRenderingBackend::mesh_rendering_hints(const ApplicationRenderingBackendMeshRenderingHints _Hints)
{
    std::shared_ptr<ApplicationRenderingBackendDirectX9> DirectX9 = graphics_api<ApplicationRenderingBackendDirectX9>();

    if(DirectX9 == NULL)
        return;

    if(_Hints & ApplicationRenderingBackendMeshRenderingHints_::ApplicationRenderingBackendMeshRenderingHints_Lines)
        DirectX9->m_Device->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
    else if(_Hints & ApplicationRenderingBackendMeshRenderingHints_::ApplicationRenderingBackendMeshRenderingHints_Triangles)
        DirectX9->m_Device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
}

// camera and view projection API
ApplicationRenderingBackend::Projections ApplicationRenderingBackend::calculate_2d_camera_view_and_projection(
    const gs_vec2f& _CameraWorldPosition,
    const gs_vec2f& _CameraResolution,
    const float     _CameraRotationAngle,
    const float     _CameraNearPlanePosition,
    const float     _CameraFarPlanePosition)
{
    const gs_vec3f cameraWorldUpAxisDirection    = gs_vec3f(0.f, 1.f, 0.f);
    const gs_vec3f cameraWorldFrontAxisDirection = gs_vec3f(0.f, 0.f, +1.f);
    const gs_vec3f cameraLocalFrontAxisDirection = gs_vector_normalize(cameraWorldFrontAxisDirection);
    const gs_vec3f cameraLocalRightAxisDirection = gs_vector_normalize(gs_vector_cross(cameraLocalFrontAxisDirection, cameraWorldUpAxisDirection));
    const gs_vec3f cameraLocalUpAxisDirection    = gs_vector_normalize(
        gs_matrix_rotate(gs_mat4f(1.f), gs_to_radians(_CameraRotationAngle), gs_vec3f(0.f, 0.f, 1.f)) * 
        gs_vec4f(gs_vector_cross(cameraLocalRightAxisDirection, cameraLocalFrontAxisDirection), 1.f));

    const gs_mat4f cameraview =
        gs_matrix_look_at(
            gs_vec3f(_CameraWorldPosition, 1),
            gs_vec3f(_CameraWorldPosition, 1) + cameraLocalFrontAxisDirection,
            cameraLocalUpAxisDirection,
            false);

    const gs_mat4f projection = gs_matrix_ortho(
        -_CameraResolution.x * 0.5f,
         _CameraResolution.x * 0.5f,
         _CameraResolution.y * 0.5f,
        -_CameraResolution.y * 0.5f,
        _CameraNearPlanePosition,
        _CameraFarPlanePosition,
        false,
        false);

    return{cameraview, projection};
}

float ApplicationRenderingBackend::calculate_object_depth(const float _Depth)
{
    return -_Depth;
}

bool ApplicationRenderingBackend::compare_objects_depths(const float _A, const float _B)
{
    return _A > _B;
}

gs_vec2f ApplicationRenderingBackend::convert_to_NDC(const gs_vec2f& _Position, const gs_vec2f& _Screen)
{
    return gs_vec2f((2.0f * _Position.x) / _Screen.x - 1.0f, 1.0f - (2.0f * _Position.y) / _Screen.y);
}